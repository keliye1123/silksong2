//
// Created by 25738 on 2026/11/26.
//

#ifndef SUNNYLAND_FALLSTATE_H
#define SUNNYLAND_FALLSTATE_H
#include "PlayerState.h"

namespace game::component::state {

	class FallState  final : public PlayerState{
		friend class game::component::PlayerComponent;

	public:
		FallState(PlayerComponent* player_component) : PlayerState(player_component) {}
		~FallState() override = default;

	protected:
		void enter() override;
		void exit() override;
		std::unique_ptr<PlayerState> handleInput(engine::core::Context &context) override;
		std::unique_ptr<PlayerState> update(float, engine::core::Context &context) override;

	};



}




#endif //SUNNYLAND_FALLSTATE_H
