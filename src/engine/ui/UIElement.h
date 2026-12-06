//
// Created by 25738 on 2026/12/4.
//

#ifndef SUNNYLAND_UIELEMENT_H
#define SUNNYLAND_UIELEMENT_H
#include <memory>
#include <vector>
#include <glm/vec2.hpp>
#include <SDL3/SDL_rect.h>

namespace engine::core {
	class Context;
}

namespace engine::utils {
	struct Rect;
}

namespace engine::ui {

	//UI元素基类
	class UIElement {

	protected:
		glm::vec2 position_;	//相对于父节点的位置
		glm::vec2 size_;
		bool visible_  =true;
		bool need_remove_ = false;

		UIElement* parent_ = nullptr;
		std::vector<std::unique_ptr<UIElement>> children_;

	public:
		UIElement(const glm::vec2& position = {0.0f,0.0f},glm::vec2 size = {0.0f,0.0f});
		//虚拟析构函数，确保派生类正确清除
		virtual ~UIElement() = default;

		UIElement(const UIElement&) = delete;
		UIElement(UIElement&&) = delete;
		UIElement& operator=(const UIElement&) = delete;
		UIElement& operator=(UIElement&&) = delete;

		virtual bool handleInput(engine::core::Context& context);
		virtual void update(float dt,engine::core::Context& context);
		virtual void render(engine::core::Context& context);

		//层次结构管理
		void addChild(std::unique_ptr<UIElement> child);
		std::unique_ptr<UIElement> removeChild(UIElement* child);
		void removeAllChildren();

		const glm::vec2& getPosition() const{return position_;}
		const glm::vec2& getSize() const{return size_;}
		bool isVisible() const{return visible_;}
		bool isNeedRemove() const{return need_remove_;}
		UIElement* getParent() const{return parent_;}
		const std::vector<std::unique_ptr<UIElement>>& getChildren() const{return children_;}

		void setSize(glm::vec2 size){size_ = size;}
		void setVisible(bool visible){visible_ = visible;}
		void setParent(UIElement* parent){parent_ = parent;}
		void setPosition(const glm::vec2& position){position_ = position;}
		void setNeedRemove(bool needRemove){need_remove_ = needRemove;}

		//辅助方法
		engine::utils::Rect getBound() const;
		glm::vec2 getScreenPosition() const;
		bool isPointInside(const glm::vec2& point) const;

	};


}



#endif //SUNNYLAND_UIELEMENT_H
