//
// Created by 25738 on 2026/11/26.
//

#ifndef SUNNYLAND_PLAYERSTATE_H
#define SUNNYLAND_PLAYERSTATE_H
#include <string>
#include <SDL3/SDL_rect.h>

#include "../PlayerComponent.h"



namespace game::component::state {

	//玩家状态机抽象基类
	class PlayerState {
		friend class game::component::PlayerComponent;

	protected:
		PlayerComponent* player_component_ = nullptr;	//指向拥有此状态的玩家组件

	public:
		PlayerState(PlayerComponent* player_component) : player_component_(player_component) {}
		virtual ~PlayerState() = default;

		PlayerState(const PlayerState&) = delete;
		PlayerState& operator=(const PlayerState&) = delete;
		PlayerState(PlayerState&&) = delete;
		PlayerState& operator=(PlayerState&&) = delete;

		void playAnimation(const std::string& animation_name);

	protected:

		//核心状态方法
		virtual void enter() = 0;
		virtual void exit() = 0;

		virtual std::unique_ptr<PlayerState> handleInput(engine::core::Context&) = 0;
		virtual std::unique_ptr<PlayerState> update(float,engine::core::Context&) = 0;

	};


}


#endif //SUNNYLAND_PLAYERSTATE_H
