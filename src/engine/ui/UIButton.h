//
// Created by 25738 on 2026/12/5.
//

#ifndef SUNNYLAND_UIBUTTON_H
#define SUNNYLAND_UIBUTTON_H

#include <functional>

#include "UIInteractive.h"

namespace engine::ui {

	class UIButton final:public UIInteractive{

	private:
		std::function<void()> callback_;

	public:
		UIButton(engine::core::Context& context,
				 const std::string& normal_sprite_id,
				 const std::string& hover_sprite_id,
				 const std::string& pressed_sprite_id,
				 const glm::vec2& position = {0.0f, 0.0f},
				 const glm::vec2& size = {0.0f, 0.0f},
				 std::function<void()> callback = nullptr);
		~UIButton() override = default;

		void clicked() override; ///< @brief 重写基类方法，当按钮被点击时调用回调函数

		void setCallback(std::function<void()> callback) {
			callback_ = std::move(callback);
		}

		std::function<void()> getCallback() const {
			return callback_;
		}
	};

}




#endif //SUNNYLAND_UIBUTTON_H
