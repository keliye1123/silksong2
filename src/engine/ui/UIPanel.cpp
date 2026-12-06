//
// Created by 25738 on 2026/12/5.
//

#include "UIPanel.h"

#include "../core/Context.h"
#include "../render/Render.h"

engine::ui::UIPanel::UIPanel(const glm::vec2 &position, const glm::vec2 &size,
                             const std::optional<engine::utils::FColor> &background_color)
		:UIElement(position, size), background_color_(background_color)
{
}

void engine::ui::UIPanel::render(engine::core::Context &context) {
	UIElement::render(context);
	if (!visible_) return;

	if (background_color_) {
		context.getRender().drawUIFilledRect(getBound(),background_color_.value());
	}
	UIElement::render(context);	//绘制子节点
}
