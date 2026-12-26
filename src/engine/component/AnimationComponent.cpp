//
// Created by 25738 on 2026/11/27.
//

#include "AnimationComponent.h"
#include "../object/GameObject.h"
#include "SpriteComponent.h"
#include <spdlog/spdlog.h>

#include "ColliderComponent.h"
#include "../render/Animation.h"

engine::component::AnimationComponent::AnimationComponent(core::Context *context) {
	context_ = context;
}

engine::component::AnimationComponent::~AnimationComponent() = default;

void engine::component::AnimationComponent::addAnimation(std::unique_ptr<render::Animation> &&animation) {
	if (!animation) return;
	std::string name = animation -> getName();
	animations_[name] = std::move(animation);
	spdlog::debug("已将动画：{}添加到GameObject:{}",name,owner_ ? owner_ -> getName() : "未知");
}

void engine::component::AnimationComponent::playAnimation(const std::string &name) {
	auto it = animations_.find(name);
	if (it == animations_.end() || !it -> second) {
		spdlog::warn("未找到GameObject:{}的动画：{}",name,owner_ ? owner_ -> getName() : "未知");
		return;
	}

	//如果已经在播放相同动画，不重新开始
	if (current_animation_ == it -> second.get() && is_playing_) {
		return;
	}

	current_animation_ = it -> second.get();
	animation_timer = 0.0f;
	is_playing_ = true;

	//立即将精灵更新到第一帧
	if (sprite_component_ && !current_animation_ -> isEmpty()) {
		const auto& first_frame = current_animation_ -> getFrame(0.0f);
		if (current_animation_ -> isMultiplSprite()) {//如果是多图片图块集，修改图片和碰撞盒
			sprite_component_ -> setSpriteById(first_frame.texture_id,first_frame.rect);
			owner_ -> getComponent<engine::component::ColliderComponent>() -> setCollider(first_frame.collider_rect);
		}else {//如果是单图片图块集，修改源矩形区域
			sprite_component_ -> setSourceRect(first_frame.rect);
		}
		spdlog::debug("GameObject:{}播放动画：{}",owner_ ? owner_ -> getName() : "未知",name);
	}
}

std::string engine::component::AnimationComponent::getCurrentAnimationName() const {
	if (current_animation_) {
		return current_animation_ -> getName();
	}
	return "";
}

bool engine::component::AnimationComponent::isAnimationFinished() const {
	if (!current_animation_ || current_animation_ ->isLoop()) {
		return false;
	}
	return animation_timer >= current_animation_ -> getTotalDuration();
}

void engine::component::AnimationComponent::init() {
	if (!owner_) {
		spdlog::error("AnimationComponent 缺少所有者");
		return;
	}

	sprite_component_ = owner_->getComponent<SpriteComponent>();
	if (!sprite_component_) {
		spdlog::error("GameObject:{}的Animation缺少SpriteComponent",owner_->getName());
		return;
	}
}

void engine::component::AnimationComponent::update(float time) {
	if (!is_playing_ ) {
		spdlog::trace("{}:更新时没有正在播放的动画或者精灵组件为空",getOwner() -> getName());
		return;
	}
	if ( !current_animation_) {
		spdlog::trace("{}：当前动画为空",getOwner() -> getName());
		return;
	}
	if (!sprite_component_) {
		spdlog::trace("{}缺少spritecomponent",getOwner() -> getName());
		return;
	}
	if (current_animation_ -> isEmpty()) {
		spdlog::trace("{}当前动画数组为空",getOwner() -> getName());
		return;
	}


	//推进计时器
	if (is_reserve_) {
		animation_timer -= time;
	}else {
		animation_timer += time;
	}


	//根据时间获取当前帧
	const auto& current_frame = current_animation_ -> getFrame(animation_timer);


	//更新精灵组件的源矩形
	if (current_animation_ -> isMultiplSprite()) {//如果是多图片图块集，修改图片和矩形区域
		sprite_component_ -> setSpriteById(current_frame.texture_id,current_frame.rect);
		owner_ -> getComponent<engine::component::ColliderComponent>() -> setCollider(current_frame.collider_rect);
	}else {//如果是单图片图块集，修改源矩形区域
		sprite_component_ -> setSourceRect(current_frame.rect);
	}

	//检查非循环动画是否结束
	if (!current_animation_ -> isLoop() && animation_timer >= current_animation_ -> getTotalDuration()) {
		animation_timer = current_animation_ -> getTotalDuration();
		if (is_one_shot_removal_) {
			owner_ -> setNeedRemove(true);
		}
	}
	if (!current_animation_ -> isLoop() && animation_timer <= 0) {
		animation_timer = 0;
		if (is_one_shot_removal_) {
			owner_ -> setNeedRemove(true);
		}
	}

}
