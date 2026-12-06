//
// Created by 25738 on 2026/12/5.
//

#include "UIButton.h"

#include <spdlog/spdlog.h>

#include "state/UINormalState.h"

engine::ui::UIButton::UIButton(engine::core::Context &context, const std::string &normal_sprite_id,
                               const std::string &hover_sprite_id, const std::string &pressed_sprite_id, const glm::vec2 &position,
                               const glm::vec2 &size, std::function<void()> callback)
		:UIInteractive(context,position,size),
		 callback_(std::move(callback))
{

	addSprite("normal",std::make_unique<engine::render::Sprite>(normal_sprite_id));
	addSprite("hover",std::make_unique<engine::render::Sprite>(hover_sprite_id));
	addSprite("pressed",std::make_unique<engine::render::Sprite>(pressed_sprite_id));

	//设置默认状态为normal
	setState(std::make_unique<engine::ui::state::UINormalState>(this));

	//设置默认音效
	addSound("hover","../assets/audio/button_hover.wav");
	addSound("pressed","../assets/audio/button_click.wav");
	spdlog::trace("UIButton构造完成");

}

void engine::ui::UIButton::clicked() {
	UIInteractive::clicked();
	if (callback_) callback_();
}
