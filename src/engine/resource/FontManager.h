//
// Created by 25738 on 2026/10/25.
//

#ifndef SUNNYLAND_FONTMANAGER_H
#define SUNNYLAND_FONTMANAGER_H

#include <string>
#include <unordered_map>
#include <SDL3_ttf/SDL_ttf.h>
#include <memory>

namespace engine::resource {
    class ResourceManager;

    class FontManager {
        friend ResourceManager;

    private:
        //删除函数，用于智能指针管理
        struct SDLFontDeleter {
            void operator()(TTF_Font* font)const {
                if (font) {
                    TTF_CloseFont(font);
                }
            }
        };

        std::unordered_map<std::string,std::unique_ptr<TTF_Font,SDLFontDeleter>> fonts_;

        TTF_TextEngine* ttf_engine_ = nullptr;

    public:
        explicit FontManager(SDL_Renderer* renderer);
        ~FontManager();

        FontManager(const FontManager&) = delete;
        FontManager& operator=(const FontManager&) = delete;
        FontManager(FontManager&&) = delete;
        FontManager& operator=(FontManager&&) = delete;

    private:
        void init(SDL_Renderer* renderer);

        void loadFonts(const std::string &filePath, int size);
        void unloadFonts(const std::string &filePath, int size);
        TTF_Font* getFont(const std::string &filePath, int size);

        void cleanFonts();
    };


}



#endif //SUNNYLAND_FONTMANAGER_H
