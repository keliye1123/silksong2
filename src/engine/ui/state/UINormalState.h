//
// Created by 25738 on 2026/12/5.
//

#ifndef SUNNYLAND_UINORMALSTATE_H
#define SUNNYLAND_UINORMALSTATE_H

#include "UIState.h"

namespace engine::ui::state {
	/**
	 * @brief 正常状态
	 *
	 * 正常状态是UI元素的默认状态。
	 */
	class UINormalState final : public UIState {
		friend class engine::ui::UIInteractive;

	public:
		UINormalState(engine::ui::UIInteractive* owner)
			: UIState(owner) {}

		~UINormalState() override = default;

	protected:
		void enter() override;
		void exit() override;

		std::unique_ptr<UIState> handleInput(
			engine::core::Context& context
		) override;
	};
}
#endif //SUNNYLAND_UINORMALSTATE_H
