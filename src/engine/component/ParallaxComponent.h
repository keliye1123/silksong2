

#ifndef SUNNYLAND_PARALLAXCOMPONENT_H
#define SUNNYLAND_PARALLAXCOMPONENT_H

#include <string>

#include "Component.h"
#include "../render/Sprite.h"
#include <glm/vec2.hpp>

namespace engine::render {
    class Sprite;
}

namespace engine::component {
    class TransfromComponent;

    class ParallaxComponent final: public Component{
        friend object::GameObject;

    private:
        TransfromComponent* transform_ = nullptr;

        engine::render::Sprite sprite_;
        glm::vec2 scroll_factor_;
        glm::bvec2 repeat_;
        bool is_hidden_;

    public:
        explicit ParallaxComponent(core::Context* context,const std::string& texture_id, const glm::vec2& scroll_factor,const glm::bvec2& repeat,bool is_hidden = false);

        //设置器
        void setSprite(const engine::render::Sprite& sprite) { sprite_ = sprite; }
        void setScrollFactor(const glm::vec2& factor) { scroll_factor_ = factor; }
        void setRepeat(const glm::bvec2& repeat) { repeat_ = repeat; }
        void setHidden(bool hidden) { is_hidden_ = hidden; }
        //获取器
        [[nodiscard]] const engine::render::Sprite& getSprite() const { return sprite_; }
        [[nodiscard]] const glm::vec2& getScrollFactor() const { return scroll_factor_; }
        [[nodiscard]] const glm::bvec2& getRepeat() const { return repeat_; }
        [[nodiscard]] bool isHidden() const { return is_hidden_; }

        void init() override;

    private:
        void handleInput() override;
        void update(float dt) override;
        void render() override;
        void clean() override;
    };

}




#endif //SUNNYLAND_PARALLAXCOMPONENT_H
