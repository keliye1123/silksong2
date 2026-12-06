//
// Created by 25738 on 2026/12/5.
//

#ifndef SUNNYLAND_UIPANEL_H
#define SUNNYLAND_UIPANEL_H
#include <optional>

#include "UIElement.h"
#include "../utils/math.h"

namespace engine::ui {

	class UIPanel final: public UIElement {

	private:
		std::optional<engine::utils::FColor> background_color_;

	public:
		explicit UIPanel(const glm::vec2& position = {0.0f,0.0f},
						 const glm::vec2& size = {0.0f,0.0f},
						 const std::optional<engine::utils::FColor>& background_color = std::nullopt);

		void setBackground_color(const std::optional<engine::utils::FColor>& color){background_color_ = color;}
		const std::optional<engine::utils::FColor>* getBackgroundColor() const{return &background_color_;}

		void render(engine::core::Context &context) override;
	};


}




#endif //SUNNYLAND_UIPANEL_H
