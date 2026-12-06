//
// Created by 25738 on 2026/12/6.
//

#include "GameState.h"

#include <spdlog/spdlog.h>

engine::core::GameState::GameState(SDL_Window *window, SDL_Renderer *renderer, State initial_state)
	:window_(window),renderer_(renderer),current_state_(initial_state)
{
	if (window_ == nullptr || renderer_ == nullptr) {
		spdlog::error("渲染器或窗口为空");
		throw std::runtime_error("窗口或渲染器不能为空");
	}
}

void engine::core::GameState::setState(State new_state) {
	if (current_state_ != new_state) {
		current_state_ = new_state;
	}else {

	}
}

glm::vec2 engine::core::GameState::getWindowSize() const {
	int width, height;
	SDL_GetWindowSize(window_, &width, &height);
	return glm::vec2(width, height);
}


void engine::core::GameState::setWindowSize(glm::vec2 new_size) {
	SDL_SetWindowSize(window_, new_size.x, new_size.y);
}

glm::vec2 engine::core::GameState::getLogicalSize() const {
	int width, height;
	SDL_GetRenderLogicalPresentation(renderer_,&width,&height,nullptr);
	return glm::vec2(width,height);
}

void engine::core::GameState::setLogicalSize(glm::vec2 new_size) {
	SDL_SetRenderLogicalPresentation(renderer_,static_cast<int>(new_size.x), static_cast<int>(new_size.y),SDL_LOGICAL_PRESENTATION_LETTERBOX);

}
