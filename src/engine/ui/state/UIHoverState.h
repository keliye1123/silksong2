//
// Created by 25738 on 2026/12/5.
//

#ifndef SUNNYLAND_UIHOVERSTATE_H
#define SUNNYLAND_UIHOVERSTATE_H
#include "UIState.h"

namespace engine::ui::state {

	/**
	 * @brief 悬停状态
	 *
	 * 当鼠标悬停在UI元素上时，会切换到该状态。
	 */
	class UIHoverState final : public UIState {
		friend class engine::ui::UIInteractive;

	public:
		UIHoverState(engine::ui::UIInteractive* owner)
			: UIState(owner) {}

		~UIHoverState() override = default;

	protected:
		void enter() override;
		void exit() override;

		std::unique_ptr<UIState> handleInput(
			engine::core::Context& context
		) override;
	};

}
#endif //SUNNYLAND_UIHOVERSTATE_H
