//
// Created by 25738 on 2026/12/2.
//

#include "AudioComponent.h"

#include <spdlog/spdlog.h>

#include "TransfromComponent.h"
#include "../audio/AudioPlayer.h"
#include "../object/GameObject.h"
#include "../render/Camera.h"

engine::component::AudioComponent::AudioComponent(engine::audio::AudioPlayer* audio_player, engine::render::Camera *camera)
:	audio_player_(audio_player),
	camera_(camera)
{
	if (!audio_player_ || !camera_) {
		spdlog::error("AudioComponent初始化失败");
	}
}

void engine::component::AudioComponent::playSound(const std::string &sound_name, int use_spatial) {

	if (use_spatial && transform_) {//使用空间定位
		//SDL_Mixer不支持空间定位，可使用左右声道
		//TODO
		//下面是简单的空间定位（150像素内播放，超过不播放）
		auto camera_center = camera_ -> getPosition() + camera_ -> getSize() / 2.0f;
		auto object_pos = transform_ -> getPosition();
		float distance = glm::length(camera_center - object_pos);
		if (distance > 150.0f) {
			spdlog::debug("AudioComponent:播放音效：{}超出范围，不播放",sound_name);
			return;
		}
		audio_player_ -> playSound(sound_name);
	}else {	//不使用空间定位
		audio_player_ -> playSound(sound_name);
	}
}

void engine::component::AudioComponent::addSound(const std::string &sound_path, const std::string &sound_name) {
	audio_player_ -> addSound(sound_path, sound_name);
}

void engine::component::AudioComponent::init() {
	if (!owner_) {
		spdlog::error("AudioPlayer缺少Owner");
		return;
	}
	transform_ = owner_ -> getComponent<TransfromComponent>();
	if (!transform_) {
		spdlog::warn("AudioComponent所在的GameObject没有Tranfrom组件,无法进行空间定位");
	}
}
