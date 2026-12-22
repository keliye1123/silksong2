//
// Created by 25738 on 2026/12/5.
//

#include "UINormalState.h"

#include <spdlog/spdlog.h>

#include "UIHoverState.h"
#include "../UIInteractive.h"
#include "../../core/Context.h"
#include "../../input/InputManager.h"

void engine::ui::state::UINormalState::enter() {
	UIState::enter();
	owner_ -> setSprite("normal");
	owner_ -> enterNormal();
}

void engine::ui::state::UINormalState::exit() {
	UIState::exit();
	owner_ -> exitNormal();
}

std::unique_ptr<engine::ui::state::UIState> engine::ui::state::UINormalState::handleInput(
	engine::core::Context &context) {
	auto& input_manager = context.getInputManager();
	auto mouse_pos = input_manager.getMousePos();
	if (owner_ -> isPointInside(mouse_pos)) {
		owner_ -> playSound("hover");
		return std::make_unique<engine::ui::state::UIHoverState>(owner_);
	}
	return nullptr;
}
