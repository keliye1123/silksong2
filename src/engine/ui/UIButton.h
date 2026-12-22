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
		std::function<void()> enterHoverCallback_;
		std::function<void()> exitHoverCallback_;
		std::function<void()> enterNormalCallback_;
		std::function<void()> exitNormalCallback_;
		std::function<void()> enterPressedCallback_;
		std::function<void()> exitPressedCallback_;

	public:
		UIButton(engine::core::Context& context,
				 const glm::vec2& position = {0.0f, 0.0f},
				 const glm::vec2& size = {0.0f, 0.0f},
				 const std::optional<std::string>& enter_hover_sound_id = std::nullopt,
				 const std::optional<std::string>& enter_pressed_sound_id = std::nullopt,
				 const std::optional<std::string>& normal_sprite_id = std::nullopt,
				 const std::optional<std::string>& hover_sprite_id = std::nullopt,
				 const std::optional<std::string>& pressed_sprite_id = std::nullopt,
				 std::function<void()> enterNormalCallback = nullptr,
				 std::function<void()> exitNormalCallback = nullptr,
				 std::function<void()> enterHoverCallback = nullptr,
				 std::function<void()> exitHoverCallback = nullptr,
				 std::function<void()> enterPressedCallback = nullptr,
				 std::function<void()> exitPressedCallback = nullptr);
		~UIButton() override = default;

		void enterHover()override;	  ///< @brief 如果有光标进入事件，则重写该方法
		void exitHover()override;   ///< @brief 如果有光标离开事件，则重写该方法
		void enterNormal()override;
		void exitNormal()override;
		void enterPressed()override;
		void exitPressed()override;

		void setEnterNormalCallback(std::function<void()> callback){enterNormalCallback_ = std::move(callback);}
		void setEnterHoverCallback(std::function<void()> callback){enterHoverCallback_ = std::move(callback);}
		void setEnterPressedCallback(std::function<void()> callback){enterPressedCallback_ = std::move(callback);}

		void setExitNormalCallback(std::function<void()> callback){exitNormalCallback_ = std::move(callback);}
		void setExitHoverCallback(std::function<void()> callback){exitHoverCallback_ = std::move(callback);}
		void setExitPressedCallback(std::function<void()> callback){exitPressedCallback_ = std::move(callback);}

		[[nodiscard]] std::function<void()> getEnterNormalCallback(){return enterNormalCallback_;}
		[[nodiscard]] std::function<void()> getEnterHoverCallback(){return enterHoverCallback_;}
		[[nodiscard]] std::function<void()> getEnterPressedCallback(){return enterPressedCallback_;}

		[[nodiscard]] std::function<void()> getExitNormalCallback(){return exitNormalCallback_;}
		[[nodiscard]] std::function<void()> getExitHoverCallback(){return exitHoverCallback_;}
		[[nodiscard]] std::function<void()> getExitPressedCallback(){return exitPressedCallback_;}

	};

}




#endif //SUNNYLAND_UIBUTTON_H
