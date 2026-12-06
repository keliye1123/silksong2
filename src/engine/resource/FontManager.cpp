//
// Created by 25738 on 2026/10/25.
//


#include "FontManager.h"
#include <spdlog/spdlog.h>

namespace engine::resource {
    FontManager::FontManager(SDL_Renderer* renderer) {
        init(renderer);
    }

    FontManager::~FontManager() {
        cleanFonts();
        if (ttf_engine_) {
            TTF_DestroyRendererTextEngine(ttf_engine_);
        }
        TTF_Quit();
        spdlog::trace("TTF退出成功");
    }

    void FontManager::init(SDL_Renderer* renderer) {
        if (!renderer) {
            spdlog::error("字体初始化失败,renderer指针为空");
            throw std::runtime_error("TTF_Init()初始化失败:renderer指针为空");
            return;
        }
        ttf_engine_ = TTF_CreateRendererTextEngine(renderer);
        if (!TTF_Init()) {
            spdlog::error("字体初始化失败{}",SDL_GetError());
            throw std::runtime_error("TTF_Init()初始化失败");
            return;
        }
        spdlog::debug("字体初始化成功");
    }

    void FontManager::loadFonts(const std::string &filePath, int size) {
        TTF_Font * font = TTF_OpenFont(filePath.c_str(),size);
        if (!font) {
            spdlog::error("字体加载失败：{}-{}：{}",filePath,size,SDL_GetError());
            return;
        }
        fonts_.emplace(filePath +"-"+ std::to_string(size),font);
        spdlog::debug("字体加载成功：{}-{}：{}",filePath,size,SDL_GetError());
    }

    void FontManager::unloadFonts(const std::string &filePath, int size) {
        auto it = fonts_.find(filePath +"-"+ std::to_string(size));
        if (it != fonts_.end()) {
            fonts_.erase(it);
            spdlog::debug("字体卸载成功：{}-{}：{}",filePath,size,SDL_GetError());
        }else {
            spdlog::warn("尝试卸载不存在的字体：{}",filePath +"-"+ std::to_string(size));
        }
    }

    TTF_Font * FontManager::getFont(const std::string &filePath, int size) {
        auto it = fonts_.find(filePath +"-"+ std::to_string(size));
        if (it != fonts_.end()) {
            return it->second.get();
        }

        spdlog::warn("尝试获取不存在的字体：{}，重新获取",filePath +"-"+ std::to_string(size));
        loadFonts(filePath, size);

        it = fonts_.find(filePath +"-"+ std::to_string(size));
        if (it != fonts_.end()) {
            return it->second.get();
        }

        spdlog::error("字体加载失败：{}-{}：{}",filePath,size,SDL_GetError());
        return nullptr;

    }

    void FontManager::cleanFonts() {
        if (!fonts_.empty()) {
            spdlog::debug("正在清除所有{}个缓存字体",fonts_.size());
        }
        fonts_.clear();
    }
}
