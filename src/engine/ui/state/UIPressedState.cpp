//
// Created by 25738 on 2026/12/5.
//

#include "UIPressedState.h"

#include "../UIInteractive.h"
#include "UIHoverState.h"
#include "UINormalState.h"
#include "../../core/Context.h"
#include "../../input/InputManager.h"

void engine::ui::state::UIPressedState::enter() {
	UIState::enter();
	owner_ -> setSprite("pressed");
	owner_ -> playSound("pressed");
	owner_ -> enterPressed();
}

void engine::ui::state::UIPressedState::exit() {
	UIState::exit();
	owner_ -> exitPressed();
}

std::unique_ptr<engine::ui::state::UIState> engine::ui::state::UIPressedState::handleInput(
	engine::core::Context &context) {
	auto& input_manager = context.getInputManager();
	auto mouse_pos = input_manager.getMousePos();

	if (input_manager.isReleased("MouseLeftClick")) {
		if (!owner_->isPointInside(mouse_pos)) {
			return std::make_unique<
				engine::ui::state::UINormalState>(owner_);
		} else {
			// owner_->clicked();
			return std::make_unique<
				engine::ui::state::UIHoverState>(owner_);
		}
	}

	return nullptr;
}
