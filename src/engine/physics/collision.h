//
// Created by 25738 on 2026/11/15.
//

#ifndef SUNNYLAND_COLLISION_H
#define SUNNYLAND_COLLISION_H
#include "../component/ColliderComponent.h"

//碰撞检测方法

namespace engine::component {
    class ColliderComponent;
}

namespace engine::physics::collision {

bool checkCollision(const component::ColliderComponent& a,const component::ColliderComponent& b);

    bool checkCircleOverlap(const glm::vec2& a_center,const float& a_radius,const glm::vec2& b_center,const float& b_radius);

    bool checkAABBOverlap(glm::vec2 a_pos,glm::vec2 a_size,glm::vec2 b_pos,glm::vec2 b_size);

    bool checkAABBOverlap(const SDL_FRect& a,const SDL_FRect& b);

    bool checkPointInCircle(const glm::vec2& point,const glm::vec2& center,const float& radius);
}


#endif //SUNNYLAND_COLLISION_H
