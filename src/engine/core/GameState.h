//
// Created by 25738 on 2026/12/6.
//

#ifndef SUNNYLAND_GAMESTATE_H
#define SUNNYLAND_GAMESTATE_H
#include <SDL3/SDL_video.h>
#include <SDL3/SDL_render.h>
#include <glm/vec2.hpp>

namespace engine::core {

	enum class State {
		Title,
		Playing,
		Paused,
		GameOver,
	};

	class GameState final{
	private:
		SDL_Window* window_ = nullptr; ///< @brief SDL窗口，用于获取窗口大小
		SDL_Renderer* renderer_ = nullptr; ///< @brief SDL渲染器，用于获取逻辑分辨率
		State current_state_ = State::Title; ///< @brief 当前游戏状态

	public:
		/**
		 * @brief 构造函数，初始化游戏状态。
		 * @param window SDL窗口，必须传入有效值。
		 * @param renderer SDL渲染器，必须传入有效值。
		 * @param initial_state 游戏的初始状态，默认为 Title
		 */
		explicit GameState(SDL_Window* window,
						   SDL_Renderer* renderer,
						   State initial_state = State::Title);

		State getCurrentState() const { return current_state_; }

		void setState(State new_state);

		glm::vec2 getWindowSize() const;
		void setWindowSize(glm::vec2 new_size);

		glm::vec2 getLogicalSize() const;
		void setLogicalSize(glm::vec2 new_size);

		bool isInTitle() const { return current_state_ == State::Title; }
		bool isPlaying() const { return current_state_ == State::Playing; }
		bool isPaused() const { return current_state_ == State::Paused; }
		bool isGameOver() const { return current_state_ == State::GameOver; }
	};

}




#endif //SUNNYLAND_GAMESTATE_H
