//
// Created by 25738 on 2026/11/26.
//

#include "PlayerState.h"
#include "../../../engine/object/GameObject.h"
#include "../../../engine/component/AnimationComponent.h"
#include <spdlog/spdlog.h>

void game::component::state::PlayerState::playAnimation(const std::string &animation_name) {
	if (!player_component_) {
		spdlog::error("PlayerState没有关联的PlayerComponent,无法播放动画：{}",animation_name);
		return;
	}

	auto animation_component = player_component_->getAnimationComponent();
	if (!animation_component) {
		spdlog::error("PlayerComponent:{}没有AnimationComponent无法播放动画:{}",
			player_component_ -> getOwner() -> getName(),animation_name);
		return;
	}
	animation_component -> playAnimation(animation_name);
}
