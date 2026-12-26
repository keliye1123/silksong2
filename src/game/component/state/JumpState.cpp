//
// Created by 25738 on 2026/11/26.
//

#include "JumpState.h"

#include <spdlog/spdlog.h>

#include "FallState.h"
#include "../../../engine/component/PhysicsComponent.h"
#include "../../../engine/core/Context.h"
#include "../../../engine/input/InputManager.h"
#include "../../../engine/component/SpriteComponent.h"
#include "../../../engine/component/AudioComponent.h"

void game::component::state::JumpState::enter() {
	playAnimation("Jump");
	auto physics_component = player_component_ -> getPhysicsComponent();
	physics_component -> setVelocityY(-player_component_ -> getJumpVelocity());
	spdlog::debug("PlayerComponent进入JumpState设置初始垂直速度为:{}",physics_component -> getVelocity().y);

	if (auto* audio_component = player_component_ -> getAudioComponent();audio_component) {
		audio_component -> playSound("Jump");
	}
}

void game::component::state::JumpState::exit() {
}

std::unique_ptr<game::component::state::PlayerState> game::component::state::JumpState::handleInput(
	engine::core::Context &context) {

	auto& input_manager = context.getInputManager();
	auto physics_component = player_component_ -> getPhysicsComponent();
	auto sprite_component = player_component_ -> getSpriteComponent();

	if (input_manager.isHovering("move_left")) {
		if (physics_component -> getVelocity().x > 0.0f) {
			physics_component -> setVelocityX(0.0f);
		}
		//添加向左的力
		physics_component -> addForce({-player_component_ -> getMoveForce(),0.0f});
		sprite_component -> setFlipped(true);
	}else if (input_manager.isHovering("move_right")) {
		if (physics_component -> getVelocity().x < 0.0f) {
			physics_component -> setVelocityX(0.0f);
		}
		//添加向右的力
		physics_component -> addForce({player_component_ -> getMoveForce(),0.0f});
		sprite_component -> setFlipped(false);
	}
	return nullptr;
}

std::unique_ptr<game::component::state::PlayerState> game::component::state::JumpState::update(float,
	engine::core::Context &context) {

	//限制水平方向的最大速度
	auto physics_component = player_component_ -> getPhysicsComponent();
	auto max_speed = player_component_ -> getMaxSpeed();
	physics_component -> setVelocityX(glm::clamp(physics_component -> getVelocity().x,-max_speed,max_speed));

	//如果为正方向切换到fall
	if (physics_component -> getVelocity().y > 0.0f) {
		return std::make_unique<FallState>(player_component_);
	}
	return nullptr;
}

