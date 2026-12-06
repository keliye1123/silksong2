//
// Created by 25738 on 2026/12/5.
//

#include "UILabel.h"

#include <spdlog/spdlog.h>

engine::ui::UILabel::UILabel::UILabel(engine::render::TextRenderer& text_renderer,
                                      const std::string& text,
                                      const std::string& font_id,
                                      int font_size,
                                      const engine::utils::FColor& text_color,
                                      const glm::vec2& position)
	: UIElement(position),
	  text_renderer_(text_renderer),
	  text_(text),
	  font_id_(font_id),
	  font_size_(font_size),
	  text_color_(text_color) {
	// 获取文本渲染尺寸
	size_ = text_renderer_.getTextSize(text_, font_id_, font_size_);
	spdlog::trace("UILabel 构造完成");
}

void engine::ui::UILabel::render(engine::core::Context &context) {
	UIElement::render(context);
	if (!visible_ || text_.empty()) return;

	text_renderer_.drawUIText(text_, font_id_, font_size_,getScreenPosition(),text_color_);

	UIElement::render(context);
}

void engine::ui::UILabel::setText(const std::string &text) {
	text_ = text;
	size_ = text_renderer_.getTextSize(text_, font_id_, font_size_);
}

void engine::ui::UILabel::setFontId(const std::string &font_id) {
	font_id_ = font_id;
	size_ = text_renderer_.getTextSize(text_, font_id_, font_size_);
}

void engine::ui::UILabel::setFontSize(int font_size) {
	font_size_ = font_size;
	size_ = text_renderer_.getTextSize(text_, font_id_, font_size_);
}

void engine::ui::UILabel::setTextFColor(const engine::utils::FColor &text_color) {
	text_color_ = text_color;
}
