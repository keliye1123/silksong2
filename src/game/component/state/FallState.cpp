//
// Created by 25738 on 2026/11/26.
//

#include "FallState.h"

#include "IdleState.h"
#include "WalkState.h"
#include "../../../engine/component/PhysicsComponent.h"
#include "../../../engine/core/Context.h"
#include "../../../engine/input/InputManager.h"
#include "../../../engine/component/SpriteComponent.h"


void game::component::state::FallState::enter() {
	playAnimation("Fall");
}

void game::component::state::FallState::exit() {
}

std::unique_ptr<game::component::state::PlayerState> game::component::state::FallState::handleInput(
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

std::unique_ptr<game::component::state::PlayerState> game::component::state::FallState::update(float,
	engine::core::Context &context) {

	//限制水平方向的最大速度
	auto physics_component = player_component_ -> getPhysicsComponent();
	auto max_speed = player_component_ -> getMaxSpeed();
	physics_component -> setVelocityX(glm::clamp(physics_component -> getVelocity().x,-max_speed,max_speed));

	//如果下方有碰撞切换状态
	if (physics_component -> hasCollidedBelow()) {
		if (glm::abs(physics_component -> getVelocity().x) < 1.0f) {
			return std::make_unique<IdleState>(player_component_);
		}else {
			return std::make_unique<WalkState>(player_component_);
		}
	}
	return nullptr;
}
