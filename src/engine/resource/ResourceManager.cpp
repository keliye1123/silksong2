
#include <SDL3/SDL.h>

#include "TextureManager.h"
#include "MusicManager.h"
#include "FontManager.h"
#include "ResourceManager.h"
#include <spdlog/spdlog.h>

namespace engine::resource {

    ResourceManager::ResourceManager(SDL_Renderer* renderer) {
        init(renderer);
    }

    ResourceManager::~ResourceManager() = default;

    void ResourceManager::init(SDL_Renderer* renderer) {

        texture_manager_ = std::make_unique<TextureManager>(renderer);

        music_manager_ = std::make_unique<MusicManager>();
        font_manager_ = std::make_unique<FontManager>(renderer);

        spdlog::trace("ResourceManager初始化成功");
    }

    void ResourceManager::loadTexture(const std::string &filePath) {
        texture_manager_ -> loadTexture(filePath);
    }

    SDL_Texture* ResourceManager::getTexture(const std::string &filePath) {
        return texture_manager_ -> getTexture(filePath);
    }

    void ResourceManager::unloadTexture(const std::string &filePath) {
        texture_manager_ -> unloadTexture(filePath);
    }

    glm::vec2 ResourceManager::getTextureSize(const std::string &filePath) const{
        return texture_manager_ -> getTextureSize(filePath);
    }

    void ResourceManager::loadMusic(const std::string &filePath) {
        music_manager_ -> loadMusic(filePath);
    }

    void ResourceManager::unloadMusic(const std::string &filePath) {
        music_manager_ -> unloadMusic(filePath);
    }

    MIX_Audio * ResourceManager::getMusic(const std::string &filePath) {
        return music_manager_ -> getMusic(filePath);
    }

    void ResourceManager::loadChunk(const std::string &filePath) {
        music_manager_ -> loadChunk(filePath);
    }

    void ResourceManager::unloadChunk(const std::string &filePath) {
        music_manager_ -> unloadChunk(filePath);
    }

    MIX_Audio * ResourceManager::getChunk(const std::string &filePath) {
        return music_manager_ -> getChunk(filePath);
    }

    void ResourceManager::loadFonts(const std::string &filePath, int size) {
        font_manager_ -> loadFonts(filePath, size);
    }

    void ResourceManager::unloadFonts(const std::string &filePath, int size) {
        font_manager_ -> unloadFonts(filePath, size);
    }

    TTF_Font * ResourceManager::getFont(const std::string &filePath, int size) {
        return font_manager_ -> getFont(filePath, size);
    }

}


