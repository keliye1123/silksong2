//
// Created by 25738 on 2026/10/25.
//

#include "TextureManager.h"

#include <stdexcept>
#include <SDL3_image/SDL_image.h>
#include <spdlog/spdlog.h>

namespace engine::resource {
    TextureManager::TextureManager(SDL_Renderer *renderer) {
        init(renderer);
    }

    TextureManager::~TextureManager() {
    	if (!textures_.empty()) {
    		spdlog::debug("正在清除所有{}个缓存纹理",textures_.size());
    		textures_.clear();
    	}
    }

    void TextureManager::init(SDL_Renderer *renderer) {
        renderer_ = renderer;
        if (!renderer_) {
            throw std::runtime_error("TextureManager初始化失败，renderer指针为空");
        }
        spdlog::debug("TextureManager初始化成功");
    }

    void TextureManager::loadTexture(const std::string &filePath) {
        auto it = textures_.find(filePath);
        if (it != textures_.end()) {
            return;
        }

        SDL_Texture* raw = IMG_LoadTexture(renderer_, filePath.c_str());

        if (!SDL_SetTextureScaleMode(raw,SDL_SCALEMODE_NEAREST)) {
            spdlog::warn("无法将图片设置为邻近差值");
        }

        if (!raw) {
            spdlog::error("加载纹理失败：{}：{}",filePath,SDL_GetError());
            return;
        }

        textures_.emplace(filePath, std::unique_ptr<SDL_Texture,SDLTextureDeleter>(raw));
        spdlog::debug("成功加载并缓存纹理：{}",filePath);
    }

    void TextureManager::unloadTexture(const std::string &filePath) {
        auto it = textures_.find(filePath);
        if (it != textures_.end()) {
            spdlog::debug("成功卸载纹理：{}",filePath);
            textures_.erase(it);
        }else {
            spdlog::warn("尝试卸载不存在的纹理：{}",filePath);
        }
    }

    SDL_Texture* TextureManager::getTexture(const std::string &filePath) {
        auto it = textures_.find(filePath);
        if (it != textures_.end()) {
            return it->second.get();
        }

        spdlog::warn("纹理{}未找到，尝试加载",filePath);
        loadTexture(filePath);
        it = textures_.find(filePath);
        if (it != textures_.end()) {
            return it->second.get();
        }

        spdlog::error("加载纹理失败：{}：{}",filePath,SDL_GetError());
        return nullptr;
    }

    glm::vec2 TextureManager::getTextureSize(const std::string &filePath) {
        SDL_Texture* raw = getTexture(filePath);
        if (!raw) {
            spdlog::error("无法获取纹理{}",filePath);
            return {0,0};
        }

        glm::vec2 size;
        if (!SDL_GetTextureSize(raw, &size.x, &size.y)) {
            spdlog::error("无法获取纹理{}",filePath);
            return {0,0};
        }
        return size;
    }

}

