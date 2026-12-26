//
// Created by 25738 on 2026/10/27.
//

#ifndef SUNNYLAND_RENDER_H
#define SUNNYLAND_RENDER_H


#include <glm/glm.hpp>
#include <optional>
#include <SDL3/SDL_stdinc.h>

namespace engine::utils {
	struct FColor;
	struct Rect;
}

struct SDL_Renderer;

namespace engine::resource {
    class ResourceManager;
}

struct SDL_FRect;

namespace engine::render {

    class Camera;
    class Sprite;

    class Render final{

     private:
        Camera* camera_ = nullptr;
        SDL_Renderer* renderer_ = nullptr;
        resource::ResourceManager* resource_manager_ = nullptr;

     public:
        Render(SDL_Renderer* renderer,Camera* camera,resource::ResourceManager* resource_manager);

        Render(const Render&) = delete;
        Render& operator=(const Render&) = delete;
        Render(const Render&&) = delete;
        Render& operator=(const Render&&) = delete;

        [[nodiscard]] glm::vec2 worldToScreen(const glm::vec2& world_pos) const;
        [[nodiscard]] glm::vec2 worldToScreenWithParallax(const glm::vec2& world_pos,const glm::vec2& parallax) const;
        [[nodiscard]] glm::vec2 screenToWorld(const glm::vec2& screen_pos) const;

        void drawSprite(const Sprite& sprite,const glm::vec2& world_pos,const glm::vec2& scale = glm::vec2(1,1),double angle = 0.0f,float alpha = 1.0f,glm::vec2 scroll_factor = glm::vec2(1.0f,1.0f));

        void drawParallax(const Sprite& sprite,const glm::vec2& world_pos,const glm::vec2& scroll_factor,const glm::bvec2& repeat = {true,true},const glm::vec2& scale = glm::vec2(1,1));

        void drawUISprite(const Sprite& sprite,glm::vec2 pos,glm::vec2 size = glm::vec2(0,0),double angle = 0.0f);

    	void drawUIFilledRect(const engine::utils::Rect& rect,const engine::utils::FColor& color);

    	void drawColliderRect(const engine::utils::Rect& rect,const engine::utils::FColor& color);

        void present(); //更新清屏封装
        void clearScreen();

        void setDrawColor(Uint8 r,Uint8 g,Uint8 b,Uint8 a = 255);
        void setDrawColorFloat(float r,float g,float b,float a = 1.0f);;

        [[nodiscard]] SDL_Renderer* getRenderer()const {return renderer_;}

    private:
        std::optional<SDL_FRect> getSpriteRect(const Sprite& sprite);
        bool isInScreen(SDL_FRect rect);           //判断是否在窗口内，用于视窗口裁剪
    };


}


#endif //SUNNYLAND_RENDER_H
