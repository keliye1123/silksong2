//
// Created by 25738 on 2026/12/5.
//

#include "UIImage.h"

#include <spdlog/spdlog.h>

#include "../core/Context.h"
#include "../render/Render.h"

engine::ui::UIImage::UIImage(const std::string &texture_id, const glm::vec2 &position, const glm::vec2 &size,
                             const std::optional<SDL_FRect> &source_rect, bool is_flipped)
		:UIElement(position,size),
		 sprite_(texture_id, source_rect, is_flipped)
{
	if (texture_id.empty()) {
		spdlog::warn("UI texture id is empty");
	}
	spdlog::trace("UIImage构造完成");
}

void engine::ui::UIImage::render(engine::core::Context &context) {
	UIElement::render(context);
	if (!visible_ || sprite_.getSourceID().empty()) {
		return;
	}

	auto position = getScreenPosition();
	if (size_.x == 0.0f && size_.y == 0.0f) {//如果尺寸为0，使用原始尺寸
		context.getRender().drawUISprite(sprite_, position);
	}else {
		context.getRender().drawUISprite(sprite_, position,size_);
	}

	//渲染子元素
	UIElement::render(context);
}
