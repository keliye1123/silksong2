//
// Created by 25738 on 2026/11/15.
//


#include "collision.h"

#include <glm/detail/func_geometric.inl>

#include "Collider.h"
#include "../component/ColliderComponent.h"
#include "../component/TransfromComponent.h"
 bool engine::physics::collision::checkCollision(const component::ColliderComponent &a,
    const component::ColliderComponent &b) {

    //获取两个碰撞盒及其对应的transform信息
    auto a_collider = a.getCollider();
    auto b_collider = b.getCollider();
    auto a_transform = a.getTransform();
    auto b_transform = b.getTransform();

    //先计算最小包围盒是否碰撞
    auto a_size = a_collider -> getAABBSize()*a_transform -> getScale();
    auto b_size = b_collider -> getAABBSize()*b_transform -> getScale();
    auto a_pos = a_transform -> getPosition() + a.getOffset();
    auto b_pos = b_transform -> getPosition() + b.getOffset();

    //先计算最小包围盒
    if (!checkAABBOverlap(a_pos,a_size,b_pos,b_size)) {
        return false;
    }

    //AABB VS AABB
    if (a_collider -> getColliderType() == ColliderType::AABB && b_collider -> getColliderType() == ColliderType::AABB) {
        return true;
    }//Circle vs Circle
    else if (a_collider -> getColliderType() == ColliderType::CIRCLE && b_collider -> getColliderType() == ColliderType::CIRCLE) {
        auto a_center = a_pos + 0.5f * a_size;
        auto b_center = b_pos + 0.5f * b_size;
        auto a_radius = 0.5f * a_size.x;
        auto b_radius = 0.5f * b_size.x;
        return checkCircleOverlap(a_center,a_radius,b_center,b_radius);
    }//AABB vs Circle
     else if (a_collider -> getColliderType() == ColliderType::AABB && b_collider -> getColliderType() == ColliderType::CIRCLE) {
        auto b_center = b_pos + 0.5f * b_size;
         auto b_radius = 0.5f * b_size.x;
         auto nearest_point = glm::clamp(b_center,a_pos,a_pos + a_size);//计算圆心到AABB的最近距离
         return checkPointInCircle(nearest_point,b_center,b_radius);
     }//Circle vs AABB
     else if (a_collider -> getColliderType() == ColliderType::CIRCLE && b_collider -> getColliderType() == ColliderType::AABB) {
         auto a_center = a_pos + 0.5f * a_size;
         auto a_radius = 0.5f * a_size.x;
         auto nearest_point = glm::clamp(a_center,b_pos,b_pos + b_size);
        return checkPointInCircle(nearest_point,a_center,a_radius);
     }

    return false;
}

bool engine::physics::collision::checkCircleOverlap(const glm::vec2 &a_center, const float &a_radius,
    const glm::vec2 &b_center, const float &b_radius) {
    return (glm::length(a_center - b_center) < a_radius + b_radius);
}

bool engine::physics::collision::
checkAABBOverlap(glm::vec2 a_pos, glm::vec2 a_size, glm::vec2 b_pos, glm::vec2 b_size) {
    if (a_pos.x + a_size.x <= b_pos.x ||
        a_pos.x >= b_pos.x + b_size.x ||
        a_pos.y + a_size.y <= b_pos.y ||
        a_pos.y >= b_pos.y + b_size.y
    ) {
        return false;
    }
    return true;
}

bool engine::physics::collision::checkPointInCircle(const glm::vec2 &point, const glm::vec2 &center,
    const float &radius) {
    return (glm::length(point - center) < radius);
}

