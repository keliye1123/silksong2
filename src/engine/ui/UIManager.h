//
// Created by 25738 on 2026/12/5.
//

#ifndef SUNNYLAND_UIMANAGER_H
#define SUNNYLAND_UIMANAGER_H
#include <memory>
#include <glm/vec2.hpp>

namespace engine::core {
	class Context;
}

namespace engine::ui {
	class UIElement;
	class UIPanel;
}

namespace engine::ui {

	class UIManager final{

	private:
		std::unique_ptr<engine::ui::UIPanel> root_element_;

	public:
		UIManager();
		~UIManager();

		UIManager(const UIManager&) = delete;
		UIManager(UIManager&&) = delete;
		UIManager& operator=(const UIManager&) = delete;
		UIManager& operator=(UIManager&&) = delete;

		bool init(const glm::vec2& window_size);
		void addElement(std::unique_ptr<UIElement> element);
		UIPanel* getRootElement() const{return root_element_.get();}
		void clearElements();

		bool handleInput(engine::core::Context& context);
		void update(float dt,engine::core::Context& context);
		void render(engine::core::Context& context);
	};

}




#endif //SUNNYLAND_UIMANAGER_H
