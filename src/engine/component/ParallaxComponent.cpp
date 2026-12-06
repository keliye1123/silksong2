//
// Created by 25738 on 2026/11/3.
//

#include "ParallaxComponent.h"

#include <spdlog/spdlog.h>

#include "../core/Context.h"
#include "../object/GameObject.h"
#include "../render/Render.h"

namespace engine::component {
    ParallaxComponent::ParallaxComponent(core::Context* context,const std::string &texture_id, const glm::vec2 &scroll_factor,
        const glm::bvec2 &repeat,bool is_hidden):
    sprite_(texture_id),
    scroll_factor_(scroll_factor),
    repeat_(repeat),
    is_hidden_(is_hidden)
    {
        context_ = context;
        spdlog::trace("ParallaxComponent初始化成功，纹理ID：{}",texture_id);
    }

    void ParallaxComponent::init() {
        if (!owner_) {
            spdlog::error("ParallaxComponent初始化时，GameObject指针为空");
            return;
        }

        transform_ = owner_->getComponent<TransfromComponent>();
        if (!transform_) {
            spdlog::error("ParallaxComponent初始化在owner上没找到TransfromComponent组件");
            return;
        }
    }

    void ParallaxComponent::handleInput() {
    }

    void ParallaxComponent::update(float dt) {
    }

    void ParallaxComponent::render() {
        if (is_hidden_ || !transform_) {
            return;
        }
        context_->getRender().drawParallax(sprite_,transform_->getPosition(),scroll_factor_,repeat_);
    }

    void ParallaxComponent::clean() {
    }
}
