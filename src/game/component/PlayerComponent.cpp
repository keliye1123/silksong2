//
// Created by 25738 on 2026/12/26.
//

#include "PlayerComponent.h"

#include <spdlog/spdlog.h>

#include "state/PlayerState.h"
#include "state/IdleState.h"
#include "../../engine/object/GameObject.h"
#include "../../engine/component/PhysicsComponent.h"
#include "../../engine/component/SpriteComponent.h"
#include "../../engine/component/AnimationComponent.h"
#include "../../engine/component/AudioComponent.h"

game::component::PlayerComponent::PlayerComponent(engine::core::Context *context) {
	context_ = context;

	if (!context_) {
		spdlog::critical("创建PlayerComponent时context_为空，组件无效");
	}
}

void game::component::PlayerComponent::setState(std::unique_ptr<state::PlayerState> new_state) {
	if (!new_state) {
		spdlog::warn("尝试设置空的玩家状态！");
		return;
	}
	if (current_state_) {
		current_state_ -> exit();
	}

	current_state_ = std::move(new_state);
	spdlog::debug("玩家组件正在切换到状态：{}",typeid(*current_state_).name());
	current_state_->enter();
}

void game::component::PlayerComponent::init() {
	if (!owner_) {
		spdlog::error("player_component没有所属的游戏对象！");
		return;
	}

	transform_component_ = owner_ -> getComponent<engine::component::TransfromComponent>();
	physics_component_ = owner_ -> getComponent<engine::component::PhysicsComponent>();
	sprite_component_ = owner_ -> getComponent<engine::component::SpriteComponent>();
	animation_component_ = owner_ -> getComponent<engine::component::AnimationComponent>();
	audio_component_ = owner_ -> getComponent<engine::component::AudioComponent>();

	//检查必要组件是否存在
	if (!transform_component_ || !physics_component_ || !sprite_component_) {
		spdlog::error("Player 对象缺少必要组件");
	}

	//初始化状态机
	current_state_ = std::make_unique<state::IdleState>(this);
	if (current_state_) {
		setState(std::move(current_state_));
	}else {
		spdlog::error("初始化玩家状态失败");
	}
	spdlog::debug("player_component初始化完成");
}

void game::component::PlayerComponent::handleInput() {
	if (!current_state_) return;

	auto next_state = current_state_ -> handleInput(*context_);
	if (next_state) {
		setState(std::move(next_state));
	}
}

void game::component::PlayerComponent::update(float delta_time) {
	if (!current_state_) return;

	auto next_state = current_state_ -> update(delta_time, *context_);
	if (next_state) {
		setState(std::move(next_state));
	}
}
