//
// Created by 25738 on 2026/11/27.
//

#ifndef SUNNYLAND_ANIMATIONCOMPONENT_H
#define SUNNYLAND_ANIMATIONCOMPONENT_H

#include <map>
#include <memory>
#include <string>
#include <unordered_map>

#include "Component.h"

namespace engine::render {
	class Animation;
}

namespace engine::component {
	class SpriteComponent;

	class AnimationComponent final: public Component{

	private:
		std::unordered_map<std::string,std::unique_ptr<render::Animation>> animations_;
		SpriteComponent* sprite_component_ = nullptr;
		render::Animation* current_animation_ = nullptr;

		float animation_timer = 0.0f;	//动画计时器
		bool is_playing_ = false;
		bool is_reserve_ = false;
		bool is_one_shot_removal_ = false;	//是否在动画结束后删除GameObject

	public:
		AnimationComponent(core::Context* context);
		~AnimationComponent() override;

		AnimationComponent(const AnimationComponent&) = delete;
		AnimationComponent(AnimationComponent&&) = delete;
		AnimationComponent& operator=(const AnimationComponent&) = delete;
		AnimationComponent& operator=(AnimationComponent&&) = delete;

		void addAnimation(std::unique_ptr<render::Animation>&& animation);
		void playAnimation(const std::string& name);
		void setReserveAnimation(bool value){is_reserve_ = value;}
		void stopAnimation(){is_playing_ = false;}
		void resumeAnimation(){is_playing_ = true;}

		[[nodiscard]] std::string getCurrentAnimationName() const;
		[[nodiscard]] bool isPlaying() const{return is_playing_;}
		[[nodiscard]] bool isAnimationFinished() const;
		[[nodiscard]] bool isOneShotRemoval() const{return is_one_shot_removal_;}
		void setOneShotRemoval(bool value){is_one_shot_removal_ = value;}

		void init()override;

	private:
		void handleInput() override{}
		void update(float time) override;
		void render() override{}
		void clean() override{}

	};

}




#endif //SUNNYLAND_ANIMATIONCOMPONENT_H
