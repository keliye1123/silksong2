//
// Created by 25738 on 2026/10/29.
//

#ifndef SUNNYLAND_COMPONENT_H
#define SUNNYLAND_COMPONENT_H

namespace engine::object {
    class GameObject;
}

namespace engine::core {
    class Context;
}

namespace engine::component {

    class Component {
        friend object::GameObject;

    protected:
        object::GameObject* owner_ = nullptr;
        core::Context* context_ = nullptr;

    public:
        Component() = default;
        virtual ~Component() = default;

        Component(const Component&) = delete;
        Component(Component&&) = delete;
        Component& operator=(const Component&) = delete;
        Component& operator=(Component&&) = delete;

        void setOwner(object::GameObject* owner){owner_ = owner;}
        [[nodiscard]] object::GameObject* getOwner() const{return owner_;}

        virtual void init() = 0;

    private:
        virtual void handleInput() = 0;
        virtual void update(float dt) = 0;
        virtual void render() = 0;
        virtual void clean() = 0;
    };

}




#endif //SUNNYLAND_COMPONENT_H
