//
// Created by 25738 on 2026/11/26.
//

#ifndef SUNNYLAND_IDLE_STATE_H
#define SUNNYLAND_IDLE_STATE_H
#include "PlayerState.h"

namespace game::component::state {

	class IdleState final : public PlayerState{
		friend class game::component::PlayerComponent;
	public:
		IdleState(PlayerComponent* player_component) : PlayerState(player_component) {};
		~IdleState() override = default;

	protected:
		void enter() override;
		void exit() override;
		std::unique_ptr<PlayerState> handleInput(engine::core::Context &context) override;
		std::unique_ptr<PlayerState> update(float, engine::core::Context &context) override;
	};

}



#endif //SUNNYLAND_IDLE_STATE_H
