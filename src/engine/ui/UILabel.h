//
// Created by 25738 on 2026/12/5.
//

#ifndef SUNNYLAND_UILABEL_H
#define SUNNYLAND_UILABEL_H
#include "UIElement.h"
#include "../utils/math.h"
#include "../render/TextRenderer.h"
namespace engine::ui {

	class UILabel final:public UIElement{

	private:
		engine::render::TextRenderer& text_renderer_;
		std::string text_;
		std::string font_id_;
		int font_size_;
		engine::utils::FColor text_color_ = {1.0f,1.0f,1.0f,1.0f};

	public:
		UILabel(engine::render::TextRenderer& text_renderer,
		const std::string& text,
		const std::string& font_id,
		int font_size = 16,
		const engine::utils::FColor& text_color = {1.0f, 1.0f, 1.0f, 1.0f},
		const glm::vec2& position = {0.0f, 0.0f});

		// --- 核心方法 ---
		void render(engine::core::Context& context) override;

		// --- Setters & Getters ---
		const std::string& getText() const { return text_; }
		const std::string& getFontId() const { return font_id_; }
		int getFontSize() const { return font_size_; }
		const engine::utils::FColor& getTextFColor() const { return text_color_; }

		void setText(const std::string& text); ///< @brief 设置文本内容，同时更新尺寸
		void setFontId(const std::string& font_id); ///< @brief 设置字体ID，同时更新尺寸
		void setFontSize(int font_size); ///< @brief 设置字体大小，同时更新尺寸
		void setTextFColor(const engine::utils::FColor& text_color);
	};

}




#endif //SUNNYLAND_UILABEL_H
