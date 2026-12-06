//
// Created by 25738 on 2026/10/30.
//

#ifndef SUNNYLAND_TRANSFROMCOMPONENT_H
#define SUNNYLAND_TRANSFROMCOMPONENT_H
#include <glm/vec2.hpp>

#include "Component.h"

namespace engine::object {
    class GameObject;
}

namespace engine::component {

    class TransfromComponent final : public Component {
        friend object::GameObject;
    private:
        glm::vec2 position_ = glm::vec2{0};
        glm::vec2 scale_ = glm::vec2{1.0f,1.0f};
        float rotation_ = 0.0f;

    public:
        TransfromComponent(core::Context* context,glm::vec2 position, glm::vec2 scale = glm::vec2(1.0f,1.0f), float rotation = 0);
        ~TransfromComponent() override= default;

        TransfromComponent(const TransfromComponent&) = delete;
        TransfromComponent(TransfromComponent&&) = delete;
        TransfromComponent& operator=(const TransfromComponent&) = delete;
        TransfromComponent& operator=(TransfromComponent&&) = delete;

        void translate(glm::vec2 offset){position_ += offset;}

        void setPosition(glm::vec2 position){position_ = position;}
        void setScale(glm::vec2 scale);
        void setRotation(float rotation){rotation_ = rotation;}
        [[nodiscard]] glm::vec2 getPosition() const {return position_;}
        [[nodiscard]] glm::vec2 getScale()const{return scale_;}
        [[nodiscard]] float getRotation()const{return rotation_;}

        void init() override{};

    private:

        void handleInput() override{};
        void update(float dt) override{};
        void render() override{};
        void clean() override{};
    };

}



#endif //SUNNYLAND_TRANSFROMCOMPONENT_H
