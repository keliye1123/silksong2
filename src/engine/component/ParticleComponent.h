//
// Created by 25738 on 2026/12/22.
//

#ifndef HK_GAME2_PARTICLECOMPONENT_H
#define HK_GAME2_PARTICLECOMPONENT_H

#include <vector>
#include <glm/vec2.hpp>
#include <glm/gtc/random.hpp>
#include "../render/sprite.h"
#include "Component.h"

namespace engine::component {

	//粒子变化类型
	enum class ParticleType {
		FADE,//淡入淡出（透明度变化）
		SCALE//缩放类型(大小变化)
	};

	//粒子
	struct Particle {
		glm::vec2 position = glm::vec2(0.0f);
		glm::vec2 velocity = glm::vec2(0.0f);
		float lifeTime = 0.0f;
	};

	//粒子发射器组件
	class ParticleComponent final: public Component{

	private:
		float start_x_ = 0.0f;
		float start_y_ = 0.0f;
		float end_x_ = 0.0f;
		float end_y_ = 0.0f;
		float interval_ = 0.0f;	//发射间隔
		int max_number_of_particles_ = 0;	//最大粒子数量
		std::vector<Particle> particles_;	//粒子容器
		float timer = 0.0f;	//计时器

		//粒子属性初始设置
		ParticleType particle_enter_type_ = ParticleType::FADE;
		ParticleType particle_exit_type_ = ParticleType::FADE;
		float particle_enter_time_ = 0.0f;	//粒子淡入时间
		float particle_exit_time_ = 0.0f;	//粒子淡出时间
		float particle_lifetime_ = 0.0f;
		float particle_max_speed_ = 0.0f;
		float particle_min_speed_ = 0.0f;
		float particle_max_rotation_ = 0.0f;
		float particle_min_rotation_ = 0.0f;
		engine::render::Sprite sprite_;

	public:
		ParticleComponent() {
			//TODO
			//判断min和max是否正确
		}
		~ParticleComponent();

		ParticleComponent(const ParticleComponent&) = delete;
		ParticleComponent(ParticleComponent&&) = delete;
		ParticleComponent& operator=(const ParticleComponent&) = delete;
		ParticleComponent& operator=(ParticleComponent&&) = delete;

	private:
		void update(float delta_time) override {
			timer += delta_time;

			//创建粒子
			if (timer >= interval_ && particles_.size() < max_number_of_particles_) {
				if (start_x_ > end_x_) std::swap(start_x_, end_x_);
				if (start_y_ > end_y_) std::swap(start_y_, end_y_);
				float x = glm::linearRand(start_x_, end_x_);
				float y = glm::linearRand(start_y_, end_y_);
				glm::vec2 pos = glm::vec2(x,y);
				float rotation = glm::linearRand(particle_min_rotation_,particle_max_rotation_);
				float speed = glm::linearRand(particle_min_speed_,particle_max_speed_);
				glm::vec2 velocity = glm::vec2(glm::cos(rotation) * speed,glm::sin(rotation) * speed);

				Particle particle = {pos,velocity,particle_lifetime_};
				particles_.push_back(particle);
				timer = 0.0f;
			}

			//更新粒子
			for (const auto& particle : particles_) {

			}
		}

		void render() override {

		}

	};

}




#endif //HK_GAME2_PARTICLECOMPONENT_H
