//
// Created by 25738 on 2026/11/28.
//

#include "HealthComponent.h"

#include <glm/common.hpp>
#include <spdlog/spdlog.h>

#include "../object/GameObject.h"

engine::component::HealthComponent::HealthComponent(core::Context *context, const int &maxHealth,
	float invincible_duration) {
	context_ = context;
	maxHealth_ = glm::max(maxHealth, 1);
	currentHealth_ = maxHealth;
	invincible_duration_ = invincible_duration;
}

bool engine::component::HealthComponent::takeDamage(int damage) {
	if (damage <= 0 || !isAlive()) {
		return false;
	}

	if (is_invincible_) {
		spdlog::debug("游戏对象：{}处于无敌状态，免疫了{}点伤害",owner_ ? owner_ -> getName() : "Unknown", damage);
		return false;
	}

	currentHealth_ -= damage;
	currentHealth_ = glm::max(0,currentHealth_);

	//如果受伤没死，并设置了无敌时间
	if (isAlive()  && invincible_duration_ > 0.0f) {
		setInvincible(invincible_duration_);
	}
	return true;
}

void engine::component::HealthComponent::heal(int heal) {
	if (heal <= 0 || !isAlive()) {
		return;
	}

	currentHealth_ += heal;
	currentHealth_ = glm::min(maxHealth_,currentHealth_);
}

void engine::component::HealthComponent::setMaxHealth(const int &maxHealth) {
	maxHealth_ = glm::max(maxHealth, 1);
	currentHealth_ = glm::min(maxHealth_,currentHealth_);
}

void engine::component::HealthComponent::setCurrentHealth(const int &currentHealth) {
	currentHealth_ = glm::max(0,glm::min(currentHealth,maxHealth_));
}

void engine::component::HealthComponent::setInvincible(float duration) {
	if (duration > 0.0f) {
		is_invincible_ = true;
		invincible_timer_ = duration;
		spdlog::debug("游戏对象：{}进入无敌状态，持续{}秒",owner_ ? owner_ -> getName() : "Unknown", duration);
	}else {
		//如果持续时间为0或者负数，立即取消无敌
		is_invincible_ = false;
		invincible_timer_ = 0;
		spdlog::debug("游戏对象：{}的无敌状态被手动移除",owner_ ? owner_ -> getName() : "Unknown");
	}

}

void engine::component::HealthComponent::update(float deltaTime) {
	if (is_invincible_) {
		invincible_timer_ -= deltaTime;
		if (invincible_timer_ <= 0.0f) {
			is_invincible_ = false;
			invincible_timer_ = 0.0f;
		}
	}
}
