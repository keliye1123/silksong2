//
// Created by 25738 on 2026/12/1.
//

#include "AudioPlayer.h"

#include <spdlog/spdlog.h>
#include "../resource/ResourceManager.h"

engine::audio::AudioPlayer::AudioPlayer(engine::resource::ResourceManager *resource_manager,const std::string& name)
:	mixer_(MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr)),
	resource_manager_(resource_manager),
	name_(name)
{
	if (!mixer_){
		spdlog::error("AudioPlayer:{}创建音频混合器失败：{}",name,SDL_GetError());
	}
	if (!resource_manager_) {
		spdlog::error("AudioPlayer:{}缺少resource_manager_缓存指针",name_);
	}
	spdlog::trace("AudioPlayer：{}初始化成功",name);
}

engine::audio::AudioPlayer::~AudioPlayer() {
	spdlog::trace("Mix退出成功");
}

bool engine::audio::AudioPlayer::addSound(const std::string &sound_path,const std::string& name) {
	if (tracks_.contains(name)) {
		spdlog::debug("音效名字：{}在音轨上已经存在,不加载",name,sound_path);
		return true;
	}

	if (!mixer_ || !resource_manager_) {
		spdlog::error("AudioPlayer 或 ResourceManager 尚未初始化");
		return false;
	}
	MIX_Audio* audio = resource_manager_->getChunk(sound_path);
	if (!audio) {
		spdlog::error("获取音效资源失败：{}", sound_path);
		return false;
	}

	//创建音轨
	MIX_Track* raw_track = MIX_CreateTrack(mixer_.get());
	//将音效资源载入音轨
	if (!raw_track) {
		spdlog::warn("音效路径：{}获取音效资源失败",sound_path);
		return false;
	}

	// 即使后面失败，局部 unique_ptr 也会自动销毁 track
	std::unique_ptr<MIX_Track, TrackDeleter> track(raw_track);

	if (!MIX_SetTrackAudio(track.get(), audio)) {
		spdlog::error("载入音效到音轨失败：{}", SDL_GetError());
		return false;
	}
	tracks_.emplace(name,std::move(track));
	spdlog::debug("在AudioPlayer：{}载入音效：{}",name_,sound_path);
	return true;
}

bool engine::audio::AudioPlayer::addMusic(const std::string &music_path,const std::string& name) {
	if (tracks_.contains(name)) {
		spdlog::debug("音乐名字：{}在音轨上已经存在,不加载",music_path);
		return true;
	}

	if (!mixer_ || !resource_manager_) {
		spdlog::error("AudioPlayer 或 ResourceManager 尚未初始化");
		return false;
	}
	MIX_Audio* audio = resource_manager_->getChunk(music_path);
	if (!audio) {
		spdlog::error("获取音乐资源失败：{}", music_path);
		return false;
	}

	//创建音轨
	MIX_Track* raw_track = MIX_CreateTrack(mixer_.get());
	//将音效资源载入音轨
	if (!raw_track) {
		spdlog::warn("音效路径：{}获取音效资源失败",music_path);
		return false;
	}

	// 即使后面失败，局部 unique_ptr 也会自动销毁 track
	std::unique_ptr<MIX_Track, TrackDeleter> track(raw_track);

	if (!MIX_SetTrackAudio(track.get(), audio)) {
		spdlog::error("载入音乐到音轨失败：{}", SDL_GetError());
		return false;
	}
	tracks_.emplace(name,std::move(track));
	spdlog::debug("在AudioPlayer：{}载入音乐：{}",name_,music_path);
	return true;
}

void engine::audio::AudioPlayer::playSound(const std::string& name) {
	if (!tracks_.contains(name)) {
		//音效名字不存在
		//尝试以音效名作为路径载入
		spdlog::warn("音效名：{}不存在，以其作为路径载入音效",name);
		if (!addSound(name,name)) {
			spdlog::error("音效路径：{}错误，无法播放音效",name);
			return;
		}
	}
	if (!MIX_PlayTrack(tracks_.at(name).get(), 0)) {
		spdlog::error(
			"播放音效失败：{}",
			SDL_GetError()
		);
	}
}

void engine::audio::AudioPlayer::playMusic(const std::string& name,int loops,int fade_in_ms) {
	SDL_PropertiesID props_ = SDL_CreateProperties();
	if (props_ == 0){
		spdlog::error("创建音轨属性失败：{}",SDL_GetError());
	}
	SDL_SetNumberProperty(props_,MIX_PROP_PLAY_LOOPS_NUMBER,loops);// 设置循环属性为-1，代表无限循环
	SDL_SetNumberProperty(props_,MIX_PROP_PLAY_FADE_IN_MILLISECONDS_NUMBER,fade_in_ms);// 设置淡入属性

	if (!tracks_.contains(name)) {
		//音乐名字不存在
		//尝试以音效名作为路径载入
		spdlog::warn("音乐名：{}不存在，以其作为路径载入音乐",name);
		if (!addMusic(name,name)) {
			spdlog::error("音乐路径：{}错误，无法播放音乐",name);
			SDL_DestroyProperties(props_);
			return;
		}
	}

	if (!MIX_PlayTrack(tracks_.at(name).get(), props_)) {
		spdlog::error(
			"播放音乐失败：{}",
			SDL_GetError()
		);
	}
	SDL_DestroyProperties(props_);
}

void engine::audio::AudioPlayer::stopMusic(const std::string& name,int fade_out_ms) {
	if (!tracks_.contains(name)) {
		spdlog::error("音乐名：{}不存在于AudioPlayer:{},停止失败",name,name_);
		return;
	}
	MIX_StopTrack(tracks_[name].get(),fade_out_ms);
}

void engine::audio::AudioPlayer::pauseMusic(const std::string& name) {
	if (!tracks_.contains(name)) {
		spdlog::error("音乐名：{}不存在于AudioPlayer:{},暂停失败",name,name_);
		return;
	}
	MIX_PauseTrack(tracks_[name].get());
}

void engine::audio::AudioPlayer::resumeMusic(const std::string& name) {
	if (!tracks_.contains(name)) {
		spdlog::error("音乐名：{}不存在于AudioPlayer:{},重新播放失败",name,name_);
		return;
	}
	MIX_ResumeTrack(tracks_[name].get());
}

void engine::audio::AudioPlayer::setVolumeByName(const std::string &name, float volume) {
	if (!tracks_.contains(name)) {
		spdlog::error("音乐名：{}不存在于AudioPlayer:{},设置音量失败",name,name_);
		return;
	}
	MIX_SetTrackGain(tracks_[name].get(),volume);
}

void engine::audio::AudioPlayer::setAllVolume(float volume) {
	if (volume < 0.0f) {
		spdlog::warn("AudioPlayer：{}设置音量大小小于0，请注意",name_);
		volume = 0.0f;
	}
	if (volume > 1.0f) {
		spdlog::warn("AudioPlayer：{}设置音量大小大于1，请注意",name_);
		volume = 1.0f;
	}
	MIX_SetMixerGain(mixer_.get(),volume);
}

float engine::audio::AudioPlayer::getVolumeByName(const std::string &name){
	if (!tracks_.contains(name)) {
		spdlog::error("音乐名：{}不存在于AudioPlayer:{},获取音量失败",name,name_);
		return 0.0f;
	}
	return MIX_GetTrackGain(tracks_[name].get());
}

float engine::audio::AudioPlayer::getAllVolume() const{
	return MIX_GetMixerGain(mixer_.get());
}


