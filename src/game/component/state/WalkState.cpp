//
// Created by 25738 on 2026/11/26.
//

#include "WalkState.h"

#include <spdlog/spdlog.h>

#include "IdleState.h"
#include "JumpState.h"
#include "../../../engine/core/Context.h"
#include "../../../engine/input/InputManager.h"
#include "../../../engine/component/PhysicsComponent.h"
#include "../../../engine/component/SpriteComponent.h"

void game::component::state::WalkState::enter() {
	playAnimation("Walk");
}

void game::component::state::WalkState::exit() {
}

std::unique_ptr<game::component::state::PlayerState> game::component::state::WalkState::handleInput(
	engine::core::Context &context) {

	auto& input_manager = context.getInputManager();
	auto physics_component = player_component_ -> getPhysicsComponent();
	auto sprite_component = player_component_ -> getSpriteComponent();
	if (input_manager.isPressed("move_up")) {
		return std::make_unique<JumpState>(player_component_);
	}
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
	}else {
		//如果没有按下，则切换到idlestate
		return std::make_unique<IdleState>(player_component_);
	}
	return nullptr;
}

std::unique_ptr<game::component::state::PlayerState> game::component::state::WalkState::update(float,
	engine::core::Context &context) {

	//限制最大速度
	auto physics_component = player_component_ -> getPhysicsComponent();
	auto max_speed = player_component_ -> getMaxSpeed();
	physics_component -> setVelocityX(glm::clamp(physics_component -> getVelocity().x,-max_speed,max_speed));

	return nullptr;
}
