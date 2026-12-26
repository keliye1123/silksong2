//
// Created by 25738 on 2026/11/26.
//

#ifndef SUNNYLAND_WALK_STATE_H
#define SUNNYLAND_WALK_STATE_H

#include "PlayerState.h"

namespace game::component::state {

	class WalkState final : public PlayerState {
		friend class game::component::PlayerComponent;

	public:
		WalkState(PlayerComponent* player_component) : PlayerState(player_component) {}
		~WalkState() override = default;

	protected:
		void enter() override;
		void exit() override;
		std::unique_ptr<PlayerState> handleInput(engine::core::Context &context) override;
		std::unique_ptr<PlayerState> update(float, engine::core::Context &context) override;
	};

}


#endif //SUNNYLAND_WALK_STATE_H
