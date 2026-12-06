//
// Created by 25738 on 2026/10/29.
//

#include "GameObject.h"

namespace engine::object {
    GameObject::GameObject(const std::string& name,const std::string& tag) {
        name_ = name;
        tag_ = tag;
    }

    void GameObject::update(float dt) {
        for (auto& it : components_) {
            it.second -> update(dt);
        }
    }

    void GameObject::render() {
        for (auto& it : components_) {
            it.second -> render();
        }
    }

    void GameObject::clean() {
        for (auto& it : components_) {
            it.second -> clean();
        }
        components_.clear();
    }

    void GameObject::handleInput() {
        for (auto& it : components_) {
            it.second -> handleInput();
        }
    }
}
