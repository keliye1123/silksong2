//
// Created by 25738 on 2026/12/5.
//

#include "UIInteractive.h"

#include <spdlog/spdlog.h>

#include "../audio/AudioPlayer.h"
#include "../core/Context.h"
#include "../render/Render.h"
#include "../resource/ResourceManager.h"

engine::ui::UIInteractive::UIInteractive(engine::core::Context &context, const glm::vec2 &position,
                                         const glm::vec2 &size)
		:UIElement(position, size),context_(context)
{
	spdlog::trace("UIInteractive构造完成");
}

engine::ui::UIInteractive::~UIInteractive() = default;

void engine::ui::UIInteractive::addSprite(const std::string &name, std::unique_ptr<engine::render::Sprite> sprite) {
	if (size_.x == 0.0f || size_.y == 0.0f) {
		size_ = context_.getResourceManager().getTextureSize(sprite -> getSourceID());
	}
	sprites_[name] = std::move(sprite);
}

void engine::ui::UIInteractive::setSprite(const std::string &name) {
	if (sprites_.contains(name)) {
		current_sprite_ = sprites_[name].get();
	}else {
		spdlog::warn("Sprite:{}未找到", name);
	}
}

void engine::ui::UIInteractive::addSound(const std::string &name, const std::string &path) {
	sounds_[name] = path;
}

void engine::ui::UIInteractive::playSound(const std::string &name) {
	if (sounds_.contains(name)) {
		context_.getAudioPlayer().playSound(sounds_[name]);
	}else {
		spdlog::error("Sound:{}未找到", name);
	}
}

void engine::ui::UIInteractive::setState(std::unique_ptr<engine::ui::state::UIState> state) {
	if (!state) {
		spdlog::warn("尝试设置空的状态");
		return;
	}
	if (state_) state_ -> exit();
	state_ = std::move(state);
	state_ -> enter();
}

bool engine::ui::UIInteractive::handleInput(engine::core::Context &context) {
	if (UIElement::handleInput(context)) {
		return true;
	}
	//先更新子节点，再更新自己
	if (state_ && interactive_) {
		if (auto next_state = state_ -> handleInput(context);next_state) {
			setState(std::move(next_state));
			return true;
		}
	}
	return false;
}

void engine::ui::UIInteractive::render(engine::core::Context &context) {
	UIElement::render(context);
	if (!visible_ || !current_sprite_) return;

	context_.getRender().drawUISprite(*current_sprite_,getScreenPosition(),size_);

	UIElement::render(context);
}
