//
// Created by 25738 on 2026/11/26.
//

#include "IdleState.h"

#include "JumpState.h"
#include "WalkState.h"
#include "../../../engine/component/PhysicsComponent.h"
#include "../../../engine/core/Context.h"
#include "../../../engine/input/InputManager.h"

void game::component::state::IdleState::enter() {
	playAnimation("Idle");
}

void game::component::state::IdleState::exit() {
}

std::unique_ptr<game::component::state::PlayerState> game::component::state::IdleState::handleInput(
	engine::core::Context &context) {
	auto& input_manager = context.getInputManager();
	auto physics_component = player_component_ -> getPhysicsComponent();

	if (input_manager.isHovering("move_left") || input_manager.isHovering("move_right")) {
		return std::make_unique<WalkState>(player_component_);
	}
	if (input_manager.isPressed("move_up")) {
		return std::make_unique<JumpState>(player_component_);
	}
	return nullptr;

}

std::unique_ptr<game::component::state::PlayerState> game::component::state::IdleState::update(float,
	engine::core::Context &context) {
	//应用摩擦力
	auto physics_component = player_component_ -> getPhysicsComponent();
	auto friction_factor = player_component_ -> getFrictionFactor();
	physics_component -> setVelocityX(physics_component -> getVelocityX()*friction_factor);


	return nullptr;

}
