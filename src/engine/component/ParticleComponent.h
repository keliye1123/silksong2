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
	class TransfromComponent;

	//粒子变化类型
	enum class ParticleType {
		NONE,//无淡入淡出
		FADE,//淡入淡出（透明度变化）
		SCALE//缩放类型(大小变化)
	};

	//粒子
	struct Particle {
		glm::vec2 position = glm::vec2(0.0f);
		glm::vec2 velocity = glm::vec2(0.0f);
		float life_time = 0.0f;
		float scale = 1.0f;
		float current_scale = 1.0f;
		float alpha = 1.0f;
		float current_alpha = 1.0f;

		Particle(glm::vec2 position,glm::vec2 velocity,float lifeTime,float scale,float alpha)
		:position(position),
		velocity(velocity),
		life_time(lifeTime),
		scale(scale),
		alpha(alpha) {
			current_scale = scale;
			current_alpha = alpha;
		}
	};

	//粒子发射器组件
	class ParticleComponent final: public Component{
		friend class object::GameObject;
	private:
		TransfromComponent* transform_ = nullptr;	//获取其所属对象的位置组件的引用
		float angle_ = 0.0f;		//粒子发射器延伸角度
		float length_ = 0.0f;		//粒子发射器延伸长度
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
		float particle_max_scale_ = 0.0f;
		float particle_min_scale_ = 0.0f;
		engine::render::Sprite sprite_;

	public:
		ParticleComponent(core::Context* context,
						  const std::string& texture_id,
						  std::optional<SDL_FRect> source_rect_opt = std::nullopt,
						  float angle = 0.0f,
						  float length = 0.0f,
						  float interval = 0.0f,
						  int max_number_of_particles = 0.0f,
						  ParticleType particle_enter_type = ParticleType::FADE,
						  ParticleType particle_exit_type = ParticleType::FADE,
						  float particle_enter_time = 0.0f,
						  float particle_exit_time = 0.0f,
						  float particle_lifetime = 0.0f,
						  float particle_max_speed = 0.0f,
						  float particle_min_speed = 0.0f,
						  float particle_max_rotation = 0.0f,
						  float particle_min_rotation = 0.0f,
						  float particle_max_scale = 0.0f,
						  float particle_min_scale = 0.0f);
		~ParticleComponent() override;

		ParticleComponent(const ParticleComponent&) = delete;
		ParticleComponent(ParticleComponent&&) = delete;
		ParticleComponent& operator=(const ParticleComponent&) = delete;
		ParticleComponent& operator=(ParticleComponent&&) = delete;

		void init() override;

	private:
		void handleInput() override{}
		void update(float delta_time) override;
		void render() override;
		void clean() override{}
	};

}




#endif //HK_GAME2_PARTICLECOMPONENT_H
