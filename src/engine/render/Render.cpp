//
// Created by 25738 on 2026/10/27.
//

#include "Render.h"
#include <spdlog/spdlog.h>
#include <SDL3/SDL.h>
#include "Camera.h"
#include "../resource/ResourceManager.h"
#include "../utils/math.h"
#include <SDL3/SDL_rect.h>
#include "Sprite.h"

namespace engine::render {
    Render::Render(SDL_Renderer *renderer, Camera *camera,resource::ResourceManager* resource_manager) {
        renderer_ = renderer;
        camera_ = camera;
        resource_manager_ = resource_manager;
        if (!renderer_) {
            throw std::runtime_error("渲染器初始化失败，renderer指针为空");
        }
        if (!camera_) {
            throw std::runtime_error("渲染器初始化失败，camera指针为空");
        }
        if (!resource_manager_) {
            throw std::runtime_error("渲染器初始化失败，resource_manager指针为空");
        }
        SDL_SetRenderDrawColorFloat(renderer_,0,0,0,1);
        spdlog::debug("渲染器初始化成功");
    }

    glm::vec2 Render::worldToScreen(const glm::vec2& world_pos) const {
        return world_pos - camera_ -> getPosition();
    }

    glm::vec2 Render::worldToScreenWithParallax(const glm::vec2 &world_pos, const glm::vec2 &parallax) const {
        return world_pos - camera_ -> getPosition() * parallax;
    }

    glm::vec2 Render::screenToWorld(const glm::vec2& screen_pos) const {
        return screen_pos + camera_ -> getPosition();
    }

    void Render::drawSprite(const Sprite &sprite, const glm::vec2 &world_pos, const glm::vec2 &scale, double angle,float alpha,glm::vec2 scroll_factor) {
        auto texture = resource_manager_->getTexture(sprite.getSourceID());
        if (!texture) {
            spdlog::error("无法获取ID{}的纹理",sprite.getSourceID());
            return;
        }
        auto src_rect = getSpriteRect(sprite);
        if (!src_rect.has_value()) {
            spdlog::error("无法获得精灵图的源矩形:{}",sprite.getSourceID());
            return;
        }
        glm::vec2 pos_screen = worldToScreenWithParallax(world_pos,scroll_factor);
        float scale_w = src_rect.value().w * scale.x;
        float scale_h = src_rect.value().h * scale.y;

    	SDL_SetTextureAlphaModFloat(texture, alpha);

        SDL_FRect dest_rect = {pos_screen.x,pos_screen.y,scale_w,scale_h};
        if (!isInScreen(dest_rect)) return;
        if (!SDL_RenderTextureRotated(renderer_,texture,&src_rect.value(),&dest_rect,angle,nullptr,sprite.isFlip() ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE)) {
            spdlog::error("渲染纹理{}失败：{}",sprite.getSourceID(),SDL_GetError());
        }
    	SDL_SetTextureAlphaModFloat(texture, 1.0f);
    }

    void Render::drawParallax(const Sprite &sprite,const glm::vec2 &world_pos,const glm::vec2& scroll_factor, const glm::bvec2 &repeat, const glm::vec2 &scale) {
        auto texture = resource_manager_->getTexture(sprite.getSourceID());
        if (!texture) {
            spdlog::error("无法获取ID{}的纹理",sprite.getSourceID());
            return;
        }
        auto src_rect = getSpriteRect(sprite);
        if (!src_rect.has_value()) {
            spdlog::error("无法获得精灵图的源矩形:{}",sprite.getSourceID());
            return;
        }

        glm::vec2 pos_screen = worldToScreenWithParallax(world_pos,scroll_factor);

        float scale_w = src_rect.value().w * scale.x;
        float scale_h = src_rect.value().h * scale.y;

        glm::vec2 start,stop;
        glm::vec2 screen_size = camera_ -> getSize();

        if (repeat.x) {
            start.x = glm::mod(pos_screen.x,scale_w) - scale_w;
            stop.x =screen_size.x;
        }else {
            start.x = pos_screen.x;
            stop.x = glm::min(pos_screen.x + scale_w,screen_size.x);
        }
        if (repeat.y) {
            start.y = glm::mod(pos_screen.y,scale_h) - scale_h;
            stop.y =screen_size.y;
        }else {
            start.y = pos_screen.y;
            stop.y = glm::min(pos_screen.y + scale_h,screen_size.y);
        }

        for (float y = start.y; y < stop.y; y += scale_h) {
            for (float x = start.x; x < stop.x; x += scale_w) {
                SDL_FRect dest_rect = {x,y,scale_w,scale_h};
                if (!SDL_RenderTexture(renderer_,texture,&src_rect.value(),&dest_rect)) {
                    spdlog::error("渲染视差纹理{}失败：{}",sprite.getSourceID(),SDL_GetError());
                    return;
                }
            }
        }

    }

    void Render::drawUISprite(const Sprite &sprite, glm::vec2 pos, glm::vec2 size, double angle) {
        auto texture = resource_manager_->getTexture(sprite.getSourceID());
        if (!texture) {
            spdlog::error("无法获取ID{}的纹理",sprite.getSourceID());
            return;
        }
        auto src_rect = getSpriteRect(sprite);
        if (!src_rect.has_value()) {
            spdlog::error("无法获得精灵图的源矩形:{}",sprite.getSourceID());
            return;
        }
    	auto dest_size = size;
    	if (size.x == 0.0f || size.y == 0.0f) {
    		dest_size.x = src_rect.value().w;
    		dest_size.y = src_rect.value().h;
    	}

        SDL_FRect dest_rect = {pos.x,pos.y,dest_size.x,dest_size.y};

        if (!SDL_RenderTextureRotated(renderer_,texture,&src_rect.value(),&dest_rect,angle,nullptr,sprite.isFlip() ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE)) {
            spdlog::error("渲UI染纹理{}失败：{}",sprite.getSourceID(),SDL_GetError());
        }
    }

    void Render::drawUIFilledRect(const engine::utils::Rect &rect, const engine::utils::FColor &color) {
    	setDrawColorFloat(color.r,color.g,color.b,color.a);
    	SDL_FRect sdl_rect = {
    		rect.position.x,
			rect.position.y,
			rect.size.x,
			rect.size.y
		};

    	if (!SDL_RenderFillRect(renderer_, &sdl_rect)) {
    		spdlog::error("绘制填充矩形失败: {}", SDL_GetError());
    	}

    	setDrawColor(0, 0, 0, 1.0f);
    }

    void Render::drawColliderRect(const engine::utils::Rect &rect, const engine::utils::FColor &color) {
    	setDrawColorFloat(color.r,color.g,color.b,color.a);
    	glm::vec2 pos_screen = worldToScreen(rect.position);
    	SDL_FRect sdl_rect = {
    		pos_screen.x,
			pos_screen.y,
			rect.size.x,
			rect.size.y
		};

    	if (!SDL_RenderRect(renderer_, &sdl_rect)) {
    		spdlog::error("绘制空心矩形失败: {}", SDL_GetError());
    	}

    	setDrawColor(0, 0, 0, 1.0f);
    }

    void Render::present() {
        SDL_RenderPresent(renderer_);
    }

    void Render::clearScreen() {
        if (!SDL_RenderClear(renderer_)) {
            spdlog::error("渲染器清屏失败：{}",SDL_GetError());
        }
    }

    void Render::setDrawColor(Uint8 r, Uint8 g, Uint8 b, Uint8 a) {
        if (!SDL_SetRenderDrawColor(renderer_,r,g,b,a)) {
            spdlog::error("设置渲染器颜色失败：{}",SDL_GetError());
        }
    }

    void Render::setDrawColorFloat(float r, float g, float b, float a) {
        if (!SDL_SetRenderDrawColorFloat(renderer_,r,g,b,a)) {
            spdlog::error("设置渲染器颜色失败：{}",SDL_GetError());
        }
    }

    std::optional<SDL_FRect> Render::getSpriteRect(const Sprite &sprite) {
        auto sprite_ = resource_manager_->getTexture(sprite.getSourceID());
        if (!sprite_) {
            spdlog::error("无法ID为{}的纹理",sprite.getSourceID());
            return std::nullopt;
        }

        auto src_rect = sprite.getSrcRect();
        if (src_rect.has_value()) {

            if (src_rect.value().w <= 0 || src_rect.value().h <= 0) {
                spdlog::error("源矩形尺寸无效：{}",sprite.getSourceID());
                return std::nullopt;
            }
            return src_rect;
        }else {
            spdlog::trace("{}未设置尺寸，使用整个纹理大小",sprite.getSourceID());
            SDL_FRect res = {0,0,0,0};
            if (!SDL_GetTextureSize(sprite_,&res.w,&res.h)) {
                spdlog::error("无法获取{}的纹理大小",sprite.getSourceID());
                return std::nullopt;
            }
            return res;
        }
    }

    bool Render::isInScreen(SDL_FRect rect) {
        if (rect.x + rect.w < 0 ||
            rect.y + rect.h < 0 ||
            rect.x > camera_->getSize().x ||
            rect.y > camera_->getSize().y
            ) {
            return false;
        }
        return true;
    }
}

