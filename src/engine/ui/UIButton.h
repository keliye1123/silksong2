//
// Created by 25738 on 2026/12/5.
//

#ifndef SUNNYLAND_UIBUTTON_H
#define SUNNYLAND_UIBUTTON_H

#include <functional>

#include "UIInteractive.h"

//标准按钮模版
namespace engine::ui {

	class UIButton final:public UIInteractive{

	private:
		std::function<void()> callback_;

	public:
		UIButton(engine::core::Context& context,
				 const glm::vec2& position = {0.0f, 0.0f},
				 const glm::vec2& size = {0.0f, 0.0f},
				 std::function<void()> callback = nullptr,
				 const std::optional<std::string>& enter_hover_sound_id = std::nullopt,
				 const std::optional<std::string>& enter_pressed_sound_id = std::nullopt,
				 const std::optional<std::string>& normal_sprite_id = std::nullopt,
				 const std::optional<std::string>& hover_sprite_id = std::nullopt,
				 const std::optional<std::string>& pressed_sprite_id = std::nullopt);
		~UIButton() override = default;

		void clicked() override; ///< @brief 重写基类方法，当按钮被点击时调用回调函数

		void setCallback(std::function<void()> callback) {
			callback_ = std::move(callback);
		}

		[[nodiscard]] std::function<void()> getCallback() const {
			return callback_;
		}
	};

}




#endif //SUNNYLAND_UIBUTTON_H
