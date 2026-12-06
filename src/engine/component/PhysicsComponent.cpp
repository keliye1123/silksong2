//
// Created by 25738 on 2026/11/10.
//

#include "PhysicsComponent.h"
#include "../object/GameObject.h"
#include "../physics/PhysicsEngine.h"

#include <spdlog/spdlog.h>



engine::component::PhysicsComponent::PhysicsComponent(physics::PhysicsEngine *physics_engine, bool use_gravity,
                                                      float mass)
: physics_engine_(physics_engine),
 mass_(mass >= 0.0f ? mass : 1.0f),
 use_gravity_(use_gravity)
{
    if (!physics_engine_) {
        spdlog::error("PhysicsComponent构造函数中physics_engine不能为空！");
    }
    spdlog::trace("物理组件创建完成");
}

void engine::component::PhysicsComponent::init() {
    if (!owner_) {
        spdlog::error("物理组件初始化缺少所有者");
        return;
    }
    if (!physics_engine_) {
        spdlog::error("物理组件初始化缺少物理引擎");
        return;
    }
    transfrom_ = owner_ -> getComponent<TransfromComponent>();
    if (!transfrom_) {
        spdlog::warn("物理组件的所有者缺少TransfromComponent组件");
        return;
    }

    physics_engine_ -> registerComponent(this);
    spdlog::trace("物理组件初始化成功");
}

void engine::component::PhysicsComponent::clean() {
    physics_engine_ -> unregisterComponent(this);
    spdlog::trace("物理组件清理完成");
}
