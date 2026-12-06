//
// Created by 25738 on 2026/11/28.
//

#ifndef SUNNYLAND_HEALTHCOMPONENT_H
#define SUNNYLAND_HEALTHCOMPONENT_H

#include "Component.h"

namespace engine::component {

	class HealthComponent final: public Component {
		friend class object::GameObject;

	private:
		int maxHealth_ = 1;
		int currentHealth_ = 1;
		bool is_invincible_ = false;
		float invincible_duration_ = 2.0f;
		float invincible_timer_ = 0.0f;

	public:
		HealthComponent(core::Context *context,const int& maxHealth,float invincible_duration = 2.0f);
		~HealthComponent()override = default;

		HealthComponent(const HealthComponent& other) = delete;
		HealthComponent& operator=(const HealthComponent& other) = delete;
		HealthComponent(HealthComponent&& other) noexcept = delete;
		HealthComponent& operator=(HealthComponent&& other) noexcept = delete;

		bool takeDamage(int damage);
		void heal(int heal);

		void setMaxHealth(const int& maxHealth);
		void setCurrentHealth(const int& currentHealth);
		void setInvincible(float duration);
		void setInvincibleDuration(const float& invincible_duration){invincible_duration_ = invincible_duration;}

		[[nodiscard]] bool isAlive() const{return currentHealth_ > 0;}
		[[nodiscard]] bool isInvincible() const{return is_invincible_;}
		[[nodiscard]] int getMaxHealth() const{return maxHealth_;}
		[[nodiscard]] int getCurrentHealth() const{return currentHealth_;}

		void init() override{}

		private:
		void handleInput() override{}
		void update(float deltaTime) override;
		void render() override{}
		void clean() override{}
	};

}




#endif //SUNNYLAND_HEALTHCOMPONENT_H
