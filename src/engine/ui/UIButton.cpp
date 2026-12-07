//
// Created by 25738 on 2026/12/5.
//

#include "UIButton.h"

#include <spdlog/spdlog.h>

#include "state/UINormalState.h"

engine::ui::UIButton::UIButton(engine::core::Context &context,
                               const glm::vec2 &position,
                               const glm::vec2 &size,
                               std::function<void()> callback,
							   const std::optional<std::string>& enter_hover_sound_id,
							   const std::optional<std::string>& enter_pressed_sound_id,
							   const std::optional<std::string>& normal_sprite_id,
							   const std::optional<std::string>& hover_sprite_id,
							   const std::optional<std::string>& pressed_sprite_id)
		:UIInteractive(context,position,size),callback_(std::move(callback))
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

void engine::ui::UIButton::clicked() {
	UIInteractive::clicked();
	if (callback_) callback_();
}
