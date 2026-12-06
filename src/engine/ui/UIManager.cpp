//
// Created by 25738 on 2026/12/5.
//

#include "UIManager.h"

#include <spdlog/spdlog.h>

#include "UIPanel.h"

engine::ui::UIManager::UIManager() {
	root_element_ = std::make_unique<UIPanel>(glm::vec2{0.0f,0.0f},glm::vec2{0.0f,0.0f});
	spdlog::trace("UI管理器构造完成");
}

engine::ui::UIManager::~UIManager() = default;

bool engine::ui::UIManager::init(const glm::vec2 &window_size) {
	root_element_ -> setSize(window_size);
	spdlog::trace("UI管理器已初始化根面板");
	return true;
}

void engine::ui::UIManager::addElement(std::unique_ptr<UIElement> element) {
	if (root_element_) {
		root_element_ -> addChild(std::move(element));
	}else {
		spdlog::error("无法添加元素：root_element为空");
	}
}

void engine::ui::UIManager::clearElements() {
	if (root_element_) {
		root_element_ -> removeAllChildren();
		spdlog::trace("所有UI元素已从UI管理器中清除");
	}
}

bool engine::ui::UIManager::handleInput(engine::core::Context &context) {
	if (root_element_ && root_element_ -> isVisible()) {
		if (root_element_ -> handleInput(context)) return true;
	}
	return false;
}

void engine::ui::UIManager::update(float dt, engine::core::Context &context) {
	if (root_element_ && root_element_ -> isVisible()) {
		root_element_ -> update(dt, context);
	}
}

void engine::ui::UIManager::render(engine::core::Context &context) {
	if (root_element_ && root_element_ -> isVisible()) {
		root_element_ -> render(context);
	}
}
