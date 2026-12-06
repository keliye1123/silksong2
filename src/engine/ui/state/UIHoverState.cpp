//
// Created by 25738 on 2026/12/5.
//

#include "UIHoverState.h"

#include <spdlog/spdlog.h>
#include "../../core/Context.h"
#include "../UIInteractive.h"
#include "../../input/InputManager.h"
#include "UINormalState.h"
#include "UIPressedState.h"

void engine::ui::state::UIHoverState::enter() {
	UIState::enter();

	owner_ -> setSprite("hover");
	spdlog::debug("UIHoverState::enter");
}

std::unique_ptr<engine::ui::state::UIState> engine::ui::state::UIHoverState::
handleInput(engine::core::Context &context) {
	auto& input_manager = context.getInputManager();
	auto mouse_pos = input_manager.getMousePos();

	if (!owner_->isPointInside(mouse_pos)) {
		return std::make_unique<UINormalState>(owner_);
	}

	if (input_manager.isPressed("MouseLeftClick")) {
		return std::make_unique<UIPressedState>(owner_);
	}

	return nullptr;
}
