//
// Created by 25738 on 2026/12/3.
//

#ifndef SUNNYLAND_TEXTRENDERER_H
#define SUNNYLAND_TEXTRENDERER_H

#include <SDL3/SDL_render.h>
#include <string>
#include <glm/vec2.hpp>
#include <glm/vec4.hpp>

#include "../utils/math.h"

struct TTF_TextEngine;

namespace engine::resource {
	class ResourceManager;
}

namespace engine::render {
	class Camera;

	class TextRenderer final {
	private:
		SDL_Renderer* renderer_ = nullptr;
		engine::resource::ResourceManager* resource_manager_ = nullptr;

		TTF_TextEngine* text_engine_ = nullptr;

	public:
		TextRenderer(SDL_Renderer* renderer,engine::resource::ResourceManager* resource_manager);
		~TextRenderer();

		TextRenderer(const TextRenderer&) = delete;
		TextRenderer& operator=(const TextRenderer&) = delete;
		TextRenderer(TextRenderer&&) = delete;
		TextRenderer& operator=(TextRenderer&&) = delete;

		void close();

		void drawUIText(const std::string& text,const std::string& font_id,int font_size,
						const glm::vec2& position,const engine::utils::FColor& color = {1.0f,1.0f,1.0f});

		void drawText(const Camera& camera,const std::string& text,const std::string& font_id,int font_size,
					  const glm::vec2& position,const engine::utils::FColor& color = {1.0f,1.0f,1.0f});

		glm::vec2 getTextSize(const std::string& text,const std::string& font_id,int font_size);
	};

}



#endif //SUNNYLAND_TEXTRENDERER_H
