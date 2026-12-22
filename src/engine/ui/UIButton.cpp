//
// Created by 25738 on 2026/12/5.
//

#include "UIButton.h"

#include <spdlog/spdlog.h>

#include "state/UINormalState.h"

engine::ui::UIButton::UIButton(engine::core::Context &context,
                               const glm::vec2 &position,
                               const glm::vec2 &size,
							   const std::optional<std::string>& enter_hover_sound_id,
							   const std::optional<std::string>& enter_pressed_sound_id,
							   const std::optional<std::string>& normal_sprite_id,
							   const std::optional<std::string>& hover_sprite_id,
							   const std::optional<std::string>& pressed_sprite_id,
							   std::function<void()> enterNormalCallback,
							   std::function<void()> exitNormalCallback,
							   std::function<void()> enterHoverCallback,
							   std::function<void()> exitHoverCallback,
							   std::function<void()> enterPressedCallback,
							   std::function<void()> exitPressedCallback)
:UIInteractive(context,position,size),
 enterNormalCallback_(std::move(enterNormalCallback)),
 exitNormalCallback_(std::move(exitNormalCallback)),
 enterHoverCallback_(std::move(enterHoverCallback)),
 exitHoverCallback_(std::move(exitHoverCallback)),
 enterPressedCallback_(std::move(enterPressedCallback)),
 exitPressedCallback_(std::move(exitPressedCallback))
{
	//设置按钮图片
	if (normal_sprite_id) {
		addSprite("normal",std::make_unique<engine::render::Sprite>(normal_sprite_id.value()));
	}
	if (hover_sprite_id) {
		addSprite("hover",std::make_unique<engine::render::Sprite>(hover_sprite_id.value()));
	}
	if (pressed_sprite_id) {
		addSprite("pressed",std::make_unique<engine::render::Sprite>(pressed_sprite_id.value()));
	}

	//设置默认状态为normal
	setState(std::make_unique<engine::ui::state::UINormalState>(this));

	//设置默认音效
	if (enter_hover_sound_id) {
		addSound("hover",enter_hover_sound_id.value());
	}
	if (enter_pressed_sound_id) {
		addSound("pressed",enter_pressed_sound_id.value());
	}
	spdlog::trace("UIButton构造完成");

}

void engine::ui::UIButton::enterHover() {
	UIInteractive::enterHover();
	if (enterHoverCallback_) enterHoverCallback_();
}

void engine::ui::UIButton::exitHover() {
	UIInteractive::exitHover();
	if (exitHoverCallback_) exitHoverCallback_();
}

void engine::ui::UIButton::enterNormal() {
	UIInteractive::enterNormal();
	if (enterNormalCallback_) enterNormalCallback_();
}

void engine::ui::UIButton::exitNormal() {
	UIInteractive::exitNormal();
	if (exitNormalCallback_) exitNormalCallback_();
}

void engine::ui::UIButton::enterPressed() {
	UIInteractive::enterPressed();
	if (enterPressedCallback_) enterPressedCallback_();
}

void engine::ui::UIButton::exitPressed() {
	UIInteractive::exitPressed();
	if (exitPressedCallback_) exitPressedCallback_();
}



