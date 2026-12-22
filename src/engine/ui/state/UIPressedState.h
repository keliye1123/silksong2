//
// Created by 25738 on 2026/12/5.
//

#ifndef SUNNYLAND_UIPRESSEDSTATE_H
#define SUNNYLAND_UIPRESSEDSTATE_H

#include "UIState.h"

namespace engine::ui::state {
	/**
	 * @brief 按下状态
	 *
	 * 当鼠标按下UI元素时，会切换到该状态。
	 */
	class UIPressedState final : public UIState {
		friend class engine::ui::UIInteractive;

	public:
		UIPressedState(engine::ui::UIInteractive* owner)
			: UIState(owner) {}

		~UIPressedState() override = default;

	protected:
		void enter() override;
		void exit() override;


		std::unique_ptr<UIState> handleInput(
			engine::core::Context& context
		) override;
	};
}

#endif //SUNNYLAND_UIPRESSEDSTATE_H
