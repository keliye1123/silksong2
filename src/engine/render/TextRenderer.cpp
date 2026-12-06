//
// Created by 25738 on 2026/12/3.
//

#include "TextRenderer.h"
#include "Camera.h"
#include "../resource/ResourceManager.h"
#include <SDL3_ttf/SDL_ttf.h>
#include <spdlog/spdlog.h>


namespace engine::utils {
	struct FColor;
}

engine::render::TextRenderer::
TextRenderer(SDL_Renderer *renderer, engine::resource::ResourceManager *resource_manager)
	:renderer_(renderer),
resource_manager_(resource_manager)
{
	if (!renderer_ || !resource_manager_) {
		throw std::runtime_error("TextRenderer缺少有效的SDL_Renderer和ResourceManager");
	}
	//初始化SDL_ttf
	if (!TTF_WasInit() && TTF_Init() == false) {
		throw std::runtime_error("初始化SDL_ttf失败" + std::string(SDL_GetError()));
	}

	text_engine_ = TTF_CreateRendererTextEngine(renderer_);
	if (!text_engine_) {
		spdlog::error("创建TTF_TextEngine失败：{}",SDL_GetError());
		throw std::runtime_error("创建TTF_TextEngine失败");
	}
	spdlog::trace("TextRenderer初始化成功");
}

engine::render::TextRenderer::~TextRenderer() {
	if (text_engine_) {
		close();
	}
}

void engine::render::TextRenderer::close() {
	TTF_DestroyRendererTextEngine(text_engine_);
	TTF_Quit();
}

void engine::render::TextRenderer::drawUIText(const std::string &text, const std::string &font_id, int font_size,
	const glm::vec2 &position, const engine::utils::FColor& color) {
	TTF_Font* font = resource_manager_ -> getFont(font_id,font_size);
	if (!font) {
		spdlog::warn("drawUIText 获取字体失败：{}大小：{}",font_id,font_size);
		return;
	}

	//创建临时TTF_Text对象,(效率不高，未来缓存优化)
	//TODO
	TTF_Text* temp_text_object = TTF_CreateText(text_engine_,font,text.c_str(),0);
	if (!temp_text_object) {
		spdlog::error("drawUIText创建临时TTF_Text失败：{}",SDL_GetError());
	}

	//先渲染一次黑色文字模拟影音
	TTF_SetTextColorFloat(temp_text_object,0.0f,0.0f,0.0f,1.0f);
	if (!TTF_DrawRendererText(temp_text_object,position.x + 2,position.y + 2)) {
		spdlog::error("drawUItext绘制失败：{}",SDL_GetError());
	}

	//正常绘制
	TTF_SetTextColorFloat(temp_text_object,color.r,color.g,color.b,color.a);
	if (!TTF_DrawRendererText(temp_text_object,position.x,position.y)) {
		spdlog::error("drawUItext绘制失败：{}",SDL_GetError());
	}

	//销毁临时
	TTF_DestroyText(temp_text_object);

}

void engine::render::TextRenderer::drawText(const Camera &camera, const std::string &text, const std::string &font_id,
	int font_size, const glm::vec2 &position, const engine::utils::FColor& color) {
	//应用相机变化
	glm::vec2 pos = position - camera.getPosition();

	drawUIText(text,font_id,font_size,pos,{color.r,color.g,color.b,color.a});
}

glm::vec2 engine::render::TextRenderer::
getTextSize(const std::string &text, const std::string &font_id, int font_size) {
	TTF_Font* font = resource_manager_ -> getFont(font_id,font_size);
	if (!font) {
		spdlog::warn("getTextSize 获取字体失败：{}，大小:{}",font_id,font_size);
		return glm::vec2(0,0);
	}

	TTF_Text* temp_text_object = TTF_CreateText(text_engine_,font,text.c_str(),0);
	if (!temp_text_object) {
		spdlog::error("getTextSIze 创建临时TTF_Text失败：{}",SDL_GetError());
		return glm::vec2(0,0);
	}

	int width,height;
	TTF_GetTextSize(temp_text_object,&width,&height);

	TTF_DestroyText(temp_text_object);

	return glm::vec2(static_cast<float>(width),static_cast<float>(height));


}
