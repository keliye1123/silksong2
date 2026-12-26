//
// Created by 25738 on 2026/11/26.
//

#ifndef SUNNYLAND_JUMPSTATE_H
#define SUNNYLAND_JUMPSTATE_H

#include "PlayerState.h"

namespace game::component::state {

	class JumpState  final : public PlayerState{


	public:
		JumpState(PlayerComponent* player_component) : PlayerState(player_component) {}
		~JumpState() override = default;

	protected:
		void enter() override;
		void exit() override;
		std::unique_ptr<PlayerState> handleInput(engine::core::Context &context) override;
		std::unique_ptr<PlayerState> update(float, engine::core::Context &context) override;

	};


}


#endif //SUNNYLAND_JUMPSTATE_H
