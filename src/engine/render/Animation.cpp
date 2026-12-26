//
// Created by 25738 on 2026/11/27.
//

#include "Animation.h"

#include <glm/common.hpp>
#include <utility>
#include <spdlog/spdlog.h>

engine::render::Animation::Animation(std::string name, bool loop,bool is_multipl_sprite)
	:name_(std::move(name)),loop_(loop),is_multipl_sprite_(is_multipl_sprite)
{
}

void engine::render::Animation::addFrame(const SDL_FRect &rect, float duration) {
	if (duration <= 0.0f) {
		spdlog::warn("c尝试向动画：{}添加无效持续时间的动画帧",name_);
	}
	frames_.emplace_back(rect, duration);
	total_duration_ += duration;
}

void engine::render::Animation::addFrame(const SDL_FRect &rect, float duration,const std::string &texture_id) {
	if (duration <= 0.0f) {
		spdlog::warn("c尝试向动画：{}添加无效持续时间的动画帧",name_);
	}
	frames_.emplace_back(rect, duration,texture_id);
	total_duration_ += duration;
}

void engine::render::Animation::addFrame(const SDL_FRect &rect, float duration, const std::string &texture_id,
	const SDL_FRect &collider_rect) {
	if (duration <= 0.0f) {
		spdlog::warn("c尝试向动画：{}添加无效持续时间的动画帧",name_);
	}
	frames_.emplace_back(rect, duration,texture_id,collider_rect);
	total_duration_ += duration;
}

const engine::render::AnimationFrame & engine::render::Animation::getFrame(float time) const {
	if (frames_.empty()) {
		spdlog::error("动画：{}没有帧，无法获取帧，name_");
		return frames_.back();
	}
	float current_time = time;

	if (loop_ && time > total_duration_) {
		//对循环动画用模运算获取有效时间
		current_time = glm::mod(time, total_duration_);
	}
	else if (loop_ && time < 0) {
		//对循环动画用模运算获取有效时间
		current_time = glm::mod(time, total_duration_);
	}
	else {
		//对非循环动画，如果时间超过总时长，则停留在最后一帧
		if (current_time >= total_duration_) {
			return frames_.back();
		}
		if (current_time < 0) {
			return frames_.front();
		}
	}

	//遍历找到正确帧
	float accumulated_time = 0.0f;
	for (const auto& frame : frames_) {
		accumulated_time += frame.duration;
		if (current_time < accumulated_time) {
			return frame;
		}
	}


	return frames_.back();
}
