//
// Created by 25738 on 2026/11/14.
//

#include "ColliderComponent.h"

#include <spdlog/spdlog.h>

#include "../physics/Collider.h"
#include "../object/GameObject.h"
#include "TransfromComponent.h"

engine::component::ColliderComponent::ColliderComponent(std::unique_ptr<physics::Collider> collider,
    utils::Alignment alignment, bool is_trigger, bool is_active):
    collider_(std::move(collider)),
    alignment_(alignment),
    is_trigger_(is_trigger),
    is_active_(is_active)
{
    if (!collider_) {
        spdlog::error("创建ColliderComponent时传入空的碰撞器");
    }
}

void engine::component::ColliderComponent::updateOffset() {

    if (!collider_) {return;}

    auto collider_size = collider_->getAABBSize();

    if (collider_size.x <= 0.0f || collider_size.y <= 0.0f) {
        offset_ = {0.0f, 0.0f};
        return;
    }

    auto scale = transform_ -> getScale();

    switch (alignment_) {
        case utils::Alignment::CENTER:
            offset_ = -(collider_size / 2.0f);
            break;
        case utils::Alignment::CENTER_BOTTOM:
            offset_.x = -(collider_size.x / 2.0f);
            offset_.y = -collider_size.y;
            break;
        case utils::Alignment::CENTER_TOP:
            offset_.x = -(collider_size.x / 2.0f);
            break;
        case utils::Alignment::LEFT_CENTER:
            offset_.y = -(collider_size.y / 2.0f);
            break;
        case utils::Alignment::RIGHT_CENTER:
            offset_.x = -collider_size.x;
            offset_.y = -(collider_size.y / 2.0f);
            break;
        case utils::Alignment::LEFT_TOP:
            offset_ = glm::vec2(0);
            break;
        case utils::Alignment::LEFT_BOTTOM:
            offset_.y = -collider_size.y;
            break;
        case utils::Alignment::RIGHT_TOP:
            offset_.x = -collider_size.x;
            break;
        case utils::Alignment::RIGHT_BOTTOM:
            offset_ = -collider_size;
            break;
        default:
            break;
    }

}

SDL_FRect engine::component::ColliderComponent::getWorldAABB() const {

    if (!collider_ || !transform_) {
        return {0.0f,0.0f,0.0f,0.0f};
    }
    const glm::vec2 top_left = transform_ -> getPosition() + offset_;;
    const glm::vec2 base_size = collider_->getAABBSize();
    const glm::vec2 scale = transform_ -> getScale();
    glm::vec2 scaled_size = base_size * scale;
    return {top_left.x, top_left.y, scaled_size.x, scaled_size.y};

}

void engine::component::ColliderComponent::setCollider(const SDL_FRect &collider_rect) {
	collider_->setAABBsize({collider_rect.w, collider_rect.h,});
	offset_ = {collider_rect.x, collider_rect.y};
}

void engine::component::ColliderComponent::init() {
    if (!owner_) {
        spdlog::error("ColliderComponent没有所有者");
        return;
    }
    transform_ = owner_ -> getComponent<TransfromComponent>();
    if (!transform_) {
        spdlog::error("ColliderComponent没有transform");;
        return;
    }

    updateOffset();
}
