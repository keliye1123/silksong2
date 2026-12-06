
#ifndef SUNNYLAND_RESOURCEMANAGER_H
#define SUNNYLAND_RESOURCEMANAGER_H

#include <string>
#include <memory>
#include <glm/glm.hpp>

class TextureManager;
class MusicManager;
class FontManager;

struct SDL_Renderer;
struct SDL_Texture;
struct MIX_Audio;
struct TTF_Font;

namespace engine::render {
    class Render;
}

namespace engine::resource {

    class ResourceManager {
        friend render::Render;

    private:
        std::unique_ptr<MusicManager> music_manager_;
        std::unique_ptr<TextureManager> texture_manager_;
        std::unique_ptr<FontManager> font_manager_;

    public:
        explicit ResourceManager(SDL_Renderer* renderer);
        ~ResourceManager();

        ResourceManager(const ResourceManager&) = delete;
        ResourceManager& operator=(const ResourceManager&) = delete;
        ResourceManager(ResourceManager&&) = delete;
        ResourceManager& operator=(ResourceManager&&) = delete;

        void loadTexture(const std::string& filePath);
        SDL_Texture* getTexture(const std::string& filePath);
        void unloadTexture(const std::string& filePath);
        [[nodiscard]] glm::vec2 getTextureSize(const std::string& filePath) const;

        void loadMusic(const std::string& filePath);
        void unloadMusic(const std::string& filePath);
        MIX_Audio* getMusic(const std::string& filePath);
        void loadChunk(const std::string& filePath);
        void unloadChunk(const std::string &filePath);
        MIX_Audio* getChunk(const std::string& filePath);

        void loadFonts(const std::string &filePath, int size);
        void unloadFonts(const std::string &filePath, int size);
        TTF_Font* getFont(const std::string &filePath, int size);

    private:
        void init(SDL_Renderer* renderer);

    };



}




#endif //SUNNYLAND_RESOURCEMANAGER_H
