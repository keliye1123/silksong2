

#ifndef SUNNYLAND_SPRITE_H
#define SUNNYLAND_SPRITE_H
#include <optional>
#include <string>
#include <SDL3/SDL_rect.h>

namespace engine::render {

    class Sprite final {

    private:
        std::string source_id_;
        std::optional<SDL_FRect> src_rect_;
        bool flip_ = false;

    public:
        Sprite() = default;

        explicit Sprite(const std::string& source_id,const std::optional<SDL_FRect>& src_rect = std::nullopt,bool flip = false) {
            source_id_ = source_id;
            src_rect_ = src_rect;
            flip_ = flip;
        }

        void setSourceID(const std::string& source_id) {source_id_ = source_id;}
        void setSrcRect(std::optional<SDL_FRect> src_rect) {src_rect_ = src_rect;}
        void setFlip(bool flip) {flip_ = flip;}
        [[nodiscard]] const std::string& getSourceID() const {return source_id_;}
        [[nodiscard]] const std::optional<SDL_FRect>& getSrcRect() const{return src_rect_;}
        [[nodiscard]] bool isFlip() const{return flip_;}

    };

}

#endif //SUNNYLAND_SPRITE_H
