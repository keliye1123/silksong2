//
// Created by 25738 on 2026/11/14.
//

#ifndef SUNNYLAND_COLLIDERCOMPONENT_H
#define SUNNYLAND_COLLIDERCOMPONENT_H


#include <memory>
#include <SDL3/SDL_rect.h>

#include "Component.h"
#include "PhysicsComponent.h"
#include "../utils/Alignment.h"

namespace engine::physics {
    class Collider;
}

namespace engine::component {
    class TransfromComponent;

    class ColliderComponent final : public Component{
        friend class engine::object::GameObject;

    private:
        TransfromComponent* transform_ = nullptr;

        std::unique_ptr<physics::Collider> collider_;
        glm::vec2 offset_ = glm::vec2(0.0f);
        utils::Alignment alignment_ = utils::Alignment::NONE;

        bool is_trigger_ = false;
        bool is_active_ = true;

    public:
        explicit ColliderComponent(
            std::unique_ptr<physics::Collider> collider,
            utils::Alignment alignment = utils::Alignment::NONE,
            bool is_trigger = false,
            bool is_active = true
        );

        void updateOffset();

        const TransfromComponent* getTransform() const { return transform_; }
        const physics::Collider* getCollider() const { return collider_.get(); }
        const glm::vec2& getOffset() const { return offset_; }
        utils::Alignment getAlignment() const { return alignment_; }
        SDL_FRect getWorldAABB() const;
        bool isTrigger() const { return is_trigger_; }
        bool isActive() const { return is_active_; }

        void setAlignment(utils::Alignment alignment){alignment_ = alignment;updateOffset();}
        void setOffset(glm::vec2 offset){offset_ = offset;}
        void setTrigger(bool trigger){is_trigger_ = trigger;}
        void setActive(bool active){is_active_ = active;}
    	void setCollider(const SDL_FRect& collider_rect );

        void init() override;

    private:
        void handleInput() override{}
        void update(float dt) override{}
        void render() override{}
        void clean() override{}
    };

}






#endif //SUNNYLAND_COLLIDERCOMPONENT_H
