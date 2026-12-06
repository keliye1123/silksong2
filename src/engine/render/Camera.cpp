//
// Created by 25738 on 2026/10/27.
//

#include "Camera.h"
#include <spdlog/spdlog.h>

#include "../component/TransfromComponent.h"

namespace engine::render {
    Camera::Camera(glm::vec2 position, glm::vec2 size, std::optional<glm::vec2> boundary_position,
        std::optional<glm::vec2> boundary_size) {
        position_ = position;
        size_ = size;
        boundary_position_ = boundary_position;
        boundary_size_ = boundary_size;

        spdlog::trace("相机初始化成功");
    }

    void Camera::update(float dt) {
         if (target_ == nullptr) return;
        glm::vec2 target_pos = target_-> getPosition();
        glm::vec2 desired_position = target_pos - size_ / 2.0f;

        //计算当前位置与目标位置的距离
        auto distance_ = glm::distance(position_,desired_position);
        constexpr float SNAP_THRESHOLD = 1.0f;      //设置一个距离阀值（constexpr:编译时常量，避免每次调用都计算）

        if (distance_ < SNAP_THRESHOLD) {
            //如果小于阀值直接吸附到目标
            position_ = desired_position;
        }else {
            //否则使用线性插值平滑移动
            position_ = glm::mix(position_,desired_position,smooth_speed_* dt);
            position_ = glm::vec2(glm::round(position_.x),glm::round(position_.y)); //四舍五入到整数
        }

        clampPosition();
    }

    void Camera::move(glm::vec2 offset) {
        position_ += offset;
        clampPosition();
    }

    void Camera::setTarget(component::TransfromComponent *target) {
        target_ = target;
    }

    component::TransfromComponent * Camera::getTarget() const {
        return target_;
    }

    void Camera::clampPosition() {
        if (boundary_position_.has_value() && boundary_size_.has_value()) {
            glm::vec2 min_pos = boundary_position_.value();
            glm::vec2 max_pos = boundary_position_.value() + boundary_size_.value() - size_;

            position_ = glm::clamp(position_,min_pos,max_pos);
        }
    }
}
