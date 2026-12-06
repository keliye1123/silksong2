//
// Created by 25738 on 2026/10/30.
//

#include "TransfromComponent.h"

#include "ColliderComponent.h"
#include "../object/GameObject.h"
#include "SpriteComponent.h"

engine::component::TransfromComponent::TransfromComponent(core::Context *context, glm::vec2 position, glm::vec2 scale,
                                                          float rotation) {
    context_ = context;
    position_ = position;
    scale_ = scale;
    rotation_ = rotation;
}

void engine::component::TransfromComponent::setScale(glm::vec2 scale) {
    scale_ = scale;
    if (owner_) {
        auto sprite_comp = owner_-> getComponent<SpriteComponent>();
        if (sprite_comp) {
            sprite_comp -> updateOffset();
        }
        auto collider = owner_ -> getComponent<ColliderComponent>();
        if (collider) {
            collider -> updateOffset();
        }
    }
}
