//
// Created by 25738 on 2026/12/1.
//

#ifndef SUNNYLAND_AUDIOPLAYER_H
#define SUNNYLAND_AUDIOPLAYER_H

#include <memory>
#include <string>
#include <unordered_map>
#include <SDL3_mixer/SDL_mixer.h>

namespace engine::resource {
	class ResourceManager;
}

namespace engine::audio {

	class AudioPlayer final {

	private:
		struct TrackDeleter {
			void operator () (MIX_Track* track)const {
				if (track) {
					MIX_DestroyTrack(track);
				}
			}
		};

		struct MixerDeleter {
			void operator () (MIX_Mixer* mixer)const {
				if (mixer) {
					MIX_DestroyMixer(mixer);
				}
			}
		};

		std::string name_;																	//当前AudioPlayer的名字
		engine::resource::ResourceManager* resource_manager_ = nullptr;						///<@brief  指向ResourceManager的非拥有指针
		std::unique_ptr<MIX_Mixer,MixerDeleter>  mixer_;									//当前AudioPlayer所拥有的混音器
		std::unordered_map<std::string,std::unique_ptr<MIX_Track,TrackDeleter>> tracks_;		//音轨

	public:
		explicit AudioPlayer(engine::resource::ResourceManager* resource_manager,const std::string& name = "dfault");
		~AudioPlayer();

		AudioPlayer(const AudioPlayer&) = delete;
		AudioPlayer& operator=(const AudioPlayer&) = delete;
		AudioPlayer(AudioPlayer&&) = delete;
		AudioPlayer& operator=(AudioPlayer&&) = delete;

		// 播放控制方法
		bool addSound(const std::string& sound_path,const std::string& name);

		bool addMusic(const std::string& music_path,const std::string& name);

		void playSound(const std::string& name);

		/**
		 *
		 * @param name
		 * @param loops 循环次数 -1:无限循环，0：循环一次，1：循环两次。。。。
		 * @param fade_in_ms 淡入时间单位为毫秒
		 */
		void playMusic(const std::string& name,int loops = -1,int fade_in_ms = 0);

		/**
		 *
		 * @param name
		 * @param fade_out_ms 淡出时间单位为毫秒
		 */
		void stopMusic(const std::string& name,int fade_out_ms = 0);

		void pauseMusic(const std::string& name);

		void resumeMusic(const std::string& name);

		void setVolumeByName(const std::string& name,float volume);

		void setAllVolume(float volume);

		float getVolumeByName(const std::string& name);

		[[nodiscard]] float getAllVolume()const;
	};

}




#endif //SUNNYLAND_AUDIOPLAYER_H
