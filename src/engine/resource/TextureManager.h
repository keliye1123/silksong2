//
// Created by 25738 on 2026/10/25.
//

#ifndef SUNNYLAND_TEXTUREMANAGER_H
#define SUNNYLAND_TEXTUREMANAGER_H

#include <string>
#include <unordered_map>
#include <glm/vec2.hpp>
#include <SDL3/SDL_render.h>
#include <memory>


struct SDL_Texture;
struct SDL_Renderer;

namespace engine::resource {

    class ResourceManager;

    class TextureManager {
        friend ResourceManager;

    private:
        //删除函数，用于智能指针管理
        struct SDLTextureDeleter {
            void operator()(SDL_Texture* texture) const {
                if (texture) {
                    SDL_DestroyTexture(texture);
                }
            }
        };

        std::unordered_map<std::string,std::unique_ptr<SDL_Texture,SDLTextureDeleter>> textures_;

        SDL_Renderer* renderer_ = nullptr;

    public:
        explicit TextureManager(SDL_Renderer* renderer);
    	~TextureManager();

        TextureManager(const TextureManager&) = delete;
        TextureManager& operator=(const TextureManager&) = delete;
        TextureManager(TextureManager&&) = delete;
        TextureManager& operator=(TextureManager&&) = delete;


    private:
        void init(SDL_Renderer* renderer);

        void loadTexture(const std::string& filePath);
        void unloadTexture(const std::string& filePath);
        SDL_Texture* getTexture(const std::string& filePath);
        glm::vec2 getTextureSize(const std::string& filePath);

    };


}




#endif //SUNNYLAND_TEXTUREMANAGER_H
