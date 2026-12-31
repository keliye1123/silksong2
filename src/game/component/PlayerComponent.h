//
// Created by 25738 on 2026/12/26.
//

#ifndef HK_GAME2_PLAYERCOMPONENT_H
#define HK_GAME2_PLAYERCOMPONENT_H

#include <memory>

#include "../../engine/component/Component.h"

namespace engine::component {
	class TransfromComponent;
	class PhysicsComponent;
	class SpriteComponent;
	class AnimationComponent;
	class AudioComponent;
}

namespace engine::input {
	class InputManager;
}

namespace game::component::state {
	class PlayerState;
}

namespace game::component {

	class PlayerComponent final: public engine::component::Component{
		friend class engine::object::GameObject;

	private:
		engine::component::TransfromComponent* transform_component_ = nullptr;	//缓存指针,是指向而非拥有
		engine::component::PhysicsComponent* physics_component_ = nullptr;
		engine::component::SpriteComponent* sprite_component_ = nullptr;
		engine::component::AnimationComponent* animation_component_ = nullptr;
		engine::component::AudioComponent* audio_component_ = nullptr;

		std::unique_ptr<state::PlayerState> current_state_;
		bool is_dead_ = false;

		//移动相关
		float move_force_ = 600.0f;
		float max_speed_ = 2000.0f;
		float climb_speed_ = 100.0f;
		float friction_factor_ = 0.85f;	//摩擦系数
		float jump_vel_ = 25000.0f;

	public:
		PlayerComponent(engine::core::Context* context);
		~PlayerComponent() override = default;

		PlayerComponent(const PlayerComponent&) = delete;
		PlayerComponent& operator=(const PlayerComponent&) = delete;
		PlayerComponent(PlayerComponent&&) = delete;
		PlayerComponent& operator=(PlayerComponent&&) = delete;

		[[nodiscard]] engine::component::TransfromComponent* getTransfromComponent()const{return transform_component_;}
		[[nodiscard]] engine::component::SpriteComponent* getSpriteComponent()const{return sprite_component_;}
		[[nodiscard]] engine::component::PhysicsComponent* getPhysicsComponent()const{return physics_component_;}
		[[nodiscard]] engine::component::AnimationComponent* getAnimationComponent()const{return animation_component_;}
		engine::component::AudioComponent* getAudioComponent()const{return audio_component_;}

		void setIsDead(bool is_dead){is_dead_ = is_dead;}
		void setMoveForce(float move_force){move_force_ = move_force;}
		void setMaxSpeed(float max_speed){max_speed_ = max_speed;}
		void setFrictionFactor(float friction_factor){friction_factor_ = friction_factor;}
		void setJumpVelocity(float jump_force){jump_vel_ = jump_force;}
		void setClimbSpeed(float climb_speed){climb_speed_ = climb_speed;}
		[[nodiscard]] bool isDead()const{return is_dead_;}
		[[nodiscard]] float getMoveForce() const{return move_force_;}
		[[nodiscard]] float getMaxSpeed()const{return max_speed_;}
		[[nodiscard]] float getFrictionFactor()const{return friction_factor_;}
		[[nodiscard]] float getJumpVelocity()const{return jump_vel_;}
		float getClimbSpeed()const{return climb_speed_;}

		void setState(std::unique_ptr<state::PlayerState> new_state);	//切换玩家状态

		void init() override;
	private:

		void handleInput() override;
		void update(float delta_time) override;
		void render() override{}
		void clean() override{};
	};

}



#endif //HK_GAME2_PLAYERCOMPONENT_H
