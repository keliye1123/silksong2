//
// Created by 25738 on 2026/12/22.
//

#include "ParticleComponent.h"
#include "../core/Context.h"
#include "../object/GameObject.h"
#include "../render/Render.h"
#include "TransfromComponent.h"
#include <spdlog/spdlog.h>


engine::component::ParticleComponent::ParticleComponent(core::Context *context, const std::string &texture_id,
	std::optional<SDL_FRect> source_rect_opt, float angle, float length, float interval, int max_number_of_particles,
	ParticleType particle_enter_type, ParticleType particle_exit_type, float particle_enter_time,
	float particle_exit_time, float particle_lifetime, float particle_max_speed, float particle_min_speed,
	float particle_max_rotation, float particle_min_rotation,float particle_max_scale,
	float particle_min_scale)
:sprite_(texture_id, source_rect_opt),
angle_(angle),
length_(length),
interval_(interval),
max_number_of_particles_(max_number_of_particles),
particle_enter_type_(particle_enter_type),
particle_exit_type_(particle_exit_type),
particle_enter_time_(particle_enter_time),
particle_exit_time_(particle_exit_time),
particle_lifetime_(particle_lifetime),
particle_max_speed_(particle_max_speed),
particle_min_speed_(particle_min_speed),
particle_max_rotation_(particle_max_rotation),
particle_min_rotation_(particle_min_rotation),
particle_max_scale_(particle_max_scale),
particle_min_scale_(particle_min_scale)
{
	context_ = context;
	if (!context_) {
		spdlog::critical("创建ParticleComponent时context_为空，组件无效");
	}
	if (particle_max_speed_ < particle_min_speed_) {
		std::swap(particle_max_speed_,particle_min_speed_);
		spdlog::warn("粒子发射器的粒子最大速度小于最小速度");
	}
	if (particle_max_rotation_ < particle_min_rotation_) {
		std::swap(particle_max_rotation_,particle_min_rotation_);
		spdlog::warn("粒子发射器的粒子最大角度小于最小角度");
	}
	if (particle_max_scale_ < particle_min_scale_) {
		std::swap(particle_max_scale_,particle_min_scale_);
		spdlog::warn("粒子发射器的粒子最大scale小于最小scale");
	}

	spdlog::trace("创建ParticleComponent纹理ID:{}",texture_id);
}

engine::component::ParticleComponent::~ParticleComponent() = default;

void engine::component::ParticleComponent::init() {
	if (!owner_) {
		spdlog::error("ParticleComponent在初始化前未设置所有者");
		return;
	}
	transform_ = owner_ -> getComponent<TransfromComponent>();
	if (!transform_) {
		spdlog::warn("GameObject:{}上的Particle组件需要一个TransformCOMPONENT,但未找到。");
		return;
	}

}

void engine::component::ParticleComponent::update(float delta_time){
	timer += delta_time;

	//创建初始粒子属性
	if (timer >= interval_ && particles_.size() < max_number_of_particles_) {
		float len = 0;
		if (length_ < 0) {
			len = glm::linearRand(length_,0.0f);
		}else {
			len = glm::linearRand(0.0f,length_);
		}
		glm::vec2 offset =  glm::vec2(glm::cos(angle_)*len,glm::sin(angle_)*len);		//粒子相对于发射器的初始偏移量
		glm::vec2 pos = offset + transform_->getPosition();									//粒子位置
		float rotation = glm::linearRand(particle_min_rotation_,particle_max_rotation_);
		float speed = glm::linearRand(particle_min_speed_,particle_max_speed_);
		float scale = glm::linearRand(particle_min_scale_,particle_max_scale_);
		glm::vec2 velocity = glm::vec2(glm::cos(glm::radians(rotation)) * speed,glm::sin(glm::radians(rotation)) * speed);

		Particle particle = {pos,velocity,particle_lifetime_,scale,1.0f};
		particles_.push_back(particle);
		timer = 0.0f;
	}

	//更新粒子
	for (auto particle = particles_.begin(); particle != particles_.end();) {
		//检查生命周期
		particle -> life_time -= delta_time;
		if (particle -> life_time <= 0.0f) {
			particle = particles_.erase(particle);
		}else {
			//更新粒子位置
			particle -> position += particle-> velocity*delta_time;
			//处理淡入
			if (particle_enter_type_ == ParticleType::FADE && particle_enter_time_ > 0.0f) {
				if (particle->life_time >= particle_lifetime_ - particle_exit_time_) {
					particle -> current_alpha = (particle_lifetime_ - particle->life_time) / particle_enter_time_ * particle -> alpha;
				}
			}else if (particle_enter_type_ == ParticleType::SCALE && particle_enter_time_ > 0.0f) {
				if (particle->life_time >= particle_lifetime_ - particle_exit_time_) {
					particle -> current_scale = (particle_lifetime_ - particle->life_time) / particle_enter_time_ * particle -> scale;
				}
			}


			//处理淡出
			if (particle_exit_type_ == ParticleType::FADE) {
				if (particle->life_time <= particle_exit_time_) {
					particle -> current_alpha = particle->life_time / particle_exit_time_ * particle -> alpha;
				}
			}else if (particle_exit_type_ == ParticleType::SCALE) {
				if (particle->life_time <= particle_exit_time_) {
					particle -> current_scale = particle->life_time / particle_exit_time_ * particle -> scale;
				}
			}

			++particle;
		}

	}
}

void engine::component::ParticleComponent::render()  {
	//渲染粒子
	for (const auto& particle : particles_) {
		if (!transform_ || !context_) {
			spdlog::error("粒子发射器缺少transform或context,渲染失败");
			return;
		}

		// 执行绘制
		context_ -> getRender().drawSprite( sprite_, particle.position, glm::vec2(particle.current_scale), 0,particle.current_alpha);
	}
}
