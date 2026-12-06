//
// Created by 25738 on 2026/10/25.
//



#include "MusicManager.h"

#include <spdlog/spdlog.h>

namespace engine::resource {

    MusicManager::MusicManager() {
    	spdlog::debug("MusicManager初始化成功");
    }

    MusicManager::~MusicManager() {
    	if (!music_.empty()) {
    		spdlog::debug("正在清除所有{}个缓存音乐",music_.size());
    	}
    	if (!chunk_.empty()) {
    		spdlog::debug("正在清除所有{}个缓存音效",chunk_.size());
    	}
    }

    void MusicManager::loadMusic(const std::string &filePath) {
        MIX_Audio* music = MIX_LoadAudio(nullptr, filePath.c_str(),false);
        if (!music) {
            spdlog::warn("加载音乐：{}失败",filePath);
            return;
        }
        music_.emplace(filePath,std::unique_ptr<MIX_Audio,AudioDeleter>(music));
        spdlog::debug("成功加载音乐：{}",filePath);
    }

    void MusicManager::unloadMusic(const std::string& filePath) {
        auto it = music_.find(filePath);
        if (it != music_.end()) {
            spdlog::debug("成功卸载音乐：{}",filePath);
            music_.erase(it);
        }else {
            spdlog::warn("尝试卸载不存在的音乐：{}",filePath);
        }
    }

    MIX_Audio * MusicManager::getMusic(const std::string &filePath) {
        auto it = music_.find(filePath);
        if (it != music_.end()) {
            spdlog::debug("成功找到音乐：{}",filePath);
            return it->second.get();
        }

        spdlog::warn("音乐{}未找到，尝试加载",filePath);
        loadMusic(filePath);

        it = music_.find(filePath);
        if (it != music_.end()) {
            return it->second.get();
        }

        spdlog::error("加载音乐失败：{}：{}",filePath,SDL_GetError());
        return nullptr;
    }

    void MusicManager::loadChunk(const std::string &filePath) {
        MIX_Audio* chunk = MIX_LoadAudio(nullptr, filePath.c_str(),true);
        if (!chunk) {
            spdlog::warn("加载音效：{}失败",filePath);
            return;
        }
        chunk_.emplace(filePath,std::unique_ptr<MIX_Audio,AudioDeleter>(chunk));
        spdlog::debug("成功加载音效：{}",filePath);
    }

    MIX_Audio * MusicManager::getChunk(const std::string &filePath) {
        auto it = chunk_.find(filePath);
        if (it != chunk_.end()) {
            return it->second.get();
        }

        spdlog::warn("音效{}未找到，尝试加载",filePath);
        loadChunk(filePath);

        it = chunk_.find(filePath);
        if (it != chunk_.end()) {
            return it->second.get();
        }

        spdlog::error("音效纹理失败：{}：{}",filePath,SDL_GetError());
        return nullptr;
    }

    void MusicManager::unloadChunk(const std::string &filePath) {
        auto it = chunk_.find(filePath);
        if (it != chunk_.end()) {
            spdlog::debug("成功卸载音效：{}",filePath);
            chunk_.erase(it);
        }else {
            spdlog::warn("尝试卸载不存在的音效：{}",filePath);
        }
    }

}

