//
// Created by 25738 on 2026/10/30.
//

#ifndef SUNNYLAND_SPRITECOMPONENT_H
#define SUNNYLAND_SPRITECOMPONENT_H

#include "Component.h"
#include "../render/Sprite.h"
#include "../utils/Alignment.h"
#include <glm/glm.hpp>

namespace engine::resource {
    class ResourceManager;
}

namespace engine::component {
    class TransfromComponent;
}

namespace engine::render {
    class Camera;
}



namespace engine::component {

    class SpriteComponent final : public Component{
        friend class object::GameObject;

    private:
        TransfromComponent* transform_ = nullptr;

        render::Sprite sprite_;
        utils::Alignment alignment_ = utils::Alignment::NONE;
        glm::vec2 sprite_size_ = {0.0f, 0.0f};
        glm::vec2 offset_ = {0.0f, 0.0f};
    	glm::vec2 dst_size_ = {0.0f, 0.0f};	//绘制区域的大小，在使用多图片动画时有用
    	glm::vec2 scroll_factor_ = {1.0f,1.0f};	//视差因子，默认为1
    	float alpha_ = 1.0f;
        bool is_hidden_ = false;

    public:
        SpriteComponent(
            core::Context* context,
            const std::string& texture_id,
            utils::Alignment alignment = utils::Alignment::NONE,
            std::optional<SDL_FRect> source_rect_opt = std::nullopt,
            bool is_flipped = false,
            glm::vec2 scroll_factor = glm::vec2(1.0f, 1.0f),
            float alpha_ = 1.0f
            );

        SpriteComponent(
           core::Context* context,
           render::Sprite&& sprite,
           utils::Alignment alignment = utils::Alignment::NONE,
           glm::vec2 scroll_factor = glm::vec2(1.0f, 1.0f),
           float alpha_ = 1.0f
           );

    	SpriteComponent(
		   core::Context* context,
		   glm::vec2 dst_size,
		   utils::Alignment alignment = utils::Alignment::NONE,
		   glm::vec2 scroll_factor = glm::vec2(1.0f, 1.0f),
		   float alpha_ = 1.0f
		   );

        ~SpriteComponent() override = default;

        SpriteComponent(const SpriteComponent&) = delete;
        SpriteComponent& operator=(const SpriteComponent&) = delete;
        SpriteComponent(SpriteComponent&&) = delete;
        SpriteComponent& operator=(SpriteComponent&&) = delete;

        void updateOffset();

        // Getters
        [[nodiscard]] const render::Sprite& getSprite() const { return sprite_; }
        [[nodiscard]] const std::string& getTextureId() const { return sprite_.getSourceID(); }
        [[nodiscard]] bool isFlipped() const { return sprite_.isFlip(); }
        [[nodiscard]] bool isHidden() const { return is_hidden_; }
        [[nodiscard]] const glm::vec2& getSpriteSize() const { return sprite_size_; }
        [[nodiscard]] const glm::vec2& getOffset() const { return offset_; }
        [[nodiscard]] utils::Alignment getAlignment() const { return alignment_; }
    	[[nodiscard]] glm::vec2 getDestSize() const { return dst_size_; }

        //set
    	void setFlipped(bool flipped){sprite_.setFlip(flipped);}
        void setAlignment(utils::Alignment alignment);
        void setSpriteById(const std::string& texture_id, const std::optional<SDL_FRect>& source_rect_opt);
    	void setSourceRect(const SDL_FRect& src_rect);
		void setHidden(bool hidden){is_hidden_ = hidden;}

        void init() override;

    private:
        void updateSpriteSize();

        // Component 虚函数覆盖

        void handleInput() override{}
        void update(float dt) override{}
        void render() override;
        void clean() override{}
    };

}




#endif //SUNNYLAND_SPRITECOMPONENT_H
