//
// Created by 25738 on 2026/10/30.
//

#include "SpriteComponent.h"
#include "../resource/ResourceManager.h"
#include "../object/GameObject.h"
#include "../core/Context.h"
#include "../render/Render.h"
#include "TransfromComponent.h"
#include <spdlog/spdlog.h>
#include "../utils/math.h"

#ifdef DEBUG_MODE
#include "ColliderComponent.h"
#endif

namespace engine::component {
    SpriteComponent::SpriteComponent(core::Context *context, const std::string &texture_id,
        utils::Alignment alignment, std::optional<SDL_FRect> source_rect_opt,
        bool is_flipped,glm::vec2 scroll_factor,float alpha
        ):
    sprite_(texture_id, source_rect_opt,is_flipped),
    alignment_(alignment),
	scroll_factor_(scroll_factor),
	alpha_(alpha)
    {
        context_ = context;

        if (!context_) {
            spdlog::critical("创建SpriteComponent时context_为空，组件无效");
        }
        spdlog::trace("创建SpriteComponent纹理ID:{}",texture_id);
    }

    SpriteComponent::SpriteComponent(core::Context *context, render::Sprite &&sprite,
        utils::Alignment alignment,glm::vec2 scroll_factor,float alpha):
    sprite_(std::move(sprite)),
    alignment_(alignment),
	scroll_factor_(scroll_factor),
	alpha_(alpha)
    {
        context_ = context;
    }

    SpriteComponent::SpriteComponent(core::Context *context, glm::vec2 dst_size, utils::Alignment alignment,glm::vec2 scroll_factor,float alpha)
	    :alignment_(alignment),
	scroll_factor_(scroll_factor),
	alpha_(alpha)
	{
    	dst_size_ = dst_size;
    	context_ = context;
    }

    void SpriteComponent::updateOffset() {
        switch (alignment_) {
            case utils::Alignment::CENTER:
                offset_ = -(sprite_size_ / 2.0f);
                break;
            case utils::Alignment::CENTER_BOTTOM:
                offset_.x = -(sprite_size_.x / 2.0f);
                offset_.y = -sprite_size_.y;
                break;
            case utils::Alignment::CENTER_TOP:
                offset_.x = -(sprite_size_.x / 2.0f);
                break;
            case utils::Alignment::LEFT_CENTER:
                offset_.y = -(sprite_size_.y / 2.0f);
                break;
            case utils::Alignment::RIGHT_CENTER:
                offset_.x = -sprite_size_.x;
                offset_.y = -(sprite_size_.y / 2.0f);
                break;
            case utils::Alignment::LEFT_TOP:
                offset_ = glm::vec2(0);
                break;
            case utils::Alignment::LEFT_BOTTOM:
                offset_.y = -sprite_size_.y;
                break;
            case utils::Alignment::RIGHT_TOP:
                offset_.x = -sprite_size_.x;
                break;
            case utils::Alignment::RIGHT_BOTTOM:
                offset_ = -sprite_size_;
                break;
            default:
                break;
        }
    }

    void SpriteComponent::setAlignment(utils::Alignment alignment) {
        alignment_ = alignment;
        updateOffset();
    }

    void SpriteComponent::setSpriteById(const std::string& texture_id, const std::optional<SDL_FRect>& source_rect_opt) {

        sprite_.setSourceID(texture_id);
        sprite_.setSrcRect(source_rect_opt);
        updateSpriteSize();
        updateOffset();
    }

    void SpriteComponent::setSourceRect(const SDL_FRect &src_rect) {
    	sprite_.setSrcRect(src_rect);
    }

    void SpriteComponent::updateSpriteSize() {
        if (!context_) {
            spdlog::error("context_ 为空!无法获取纹理尺寸。");
            return;
        }
        if (sprite_.getSrcRect().has_value()) {
            const auto& src_rect = sprite_.getSrcRect().value();
            sprite_size_ = {src_rect.w, src_rect.h};
        }else {
            sprite_size_ = context_ -> getResourceManager().getTextureSize(sprite_.getSourceID());
        }
    }

    void SpriteComponent::init() {
        if (!owner_) {
            spdlog::error("SpriteComponent在初始化前为设置所有者");
            return;
        }
        transform_ = owner_ -> getComponent<TransfromComponent>();
        if (!transform_) {
            spdlog::warn("GameObject:{}上的Sprite组件需要一个TransformCOMPONENT,但未找到。");
            return;
        }

        updateSpriteSize();
        updateOffset();
    }

    void SpriteComponent::render() {
        if (is_hidden_ || !transform_ || !context_) {
            return;
        }

        //获取变换信息（考虑偏移量）
        const glm::vec2& pos = transform_->getPosition() + offset_;
        const glm::vec2& scale = transform_->getScale();
        float rotation_degrees = transform_->getRotation();

        // 执行绘制
        context_ -> getRender().drawSprite( sprite_, pos, scale, rotation_degrees,alpha_,scroll_factor_);

		#ifdef DEBUG_MODE
    	//绘制碰撞盒空心矩形
    	auto* cc = owner_ -> getComponent<engine::component::ColliderComponent>();
    	if (!cc) return;
    	auto aabb = cc -> getWorldAABB();
    	engine::utils::Rect rect = {{aabb.x, aabb.y}, {aabb.w, aabb.h}};
    	context_ -> getRender().drawColliderRect(rect,{1,1,1,1});
		#endif


    }
}


