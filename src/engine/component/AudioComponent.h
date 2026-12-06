//
// Created by 25738 on 2026/12/2.
//

#ifndef SUNNYLAND_AUDIOCOMPONENT_H
#define SUNNYLAND_AUDIOCOMPONENT_H

#include "Component.h"
#include <string>

namespace engine::audio {
	class AudioPlayer;
}

namespace engine::render {
	class Camera;
}

namespace engine::component {
	class TransfromComponent;

	class AudioComponent final:public Component{
		friend class engine::object::GameObject;
	private:
		engine::audio::AudioPlayer* audio_player_;
		engine::render::Camera* camera_;
		engine::component::TransfromComponent* transform_ = nullptr;

	public:
		AudioComponent(engine::audio::AudioPlayer*,engine::render::Camera* camera);
		~AudioComponent() override = default;

		AudioComponent(const AudioComponent&) = delete;
		AudioComponent(AudioComponent&&) = delete;
		AudioComponent& operator=(const AudioComponent&) = delete;
		AudioComponent& operator=(AudioComponent&&) = delete;

		void playSound(const std::string& sound_name,int use_spatial = false);

		void addSound(const std::string& sound_path,const std::string& sound_name);

		void init() override;
	private:
		void handleInput() override{}
		void update(float delta_time) override{}
		void render() override{}
		void clean() override{}

	};

}




#endif //SUNNYLAND_AUDIOCOMPONENT_H
