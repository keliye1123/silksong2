//
// Created by 25738 on 2026/12/5.
//

#ifndef SUNNYLAND_UIIMAGE_H
#define SUNNYLAND_UIIMAGE_H
#include "UIElement.h"
#include "../render/Sprite.h"

namespace engine::ui {

	class UIImage final: public UIElement{

	protected:
		engine::render::Sprite sprite_;

	public:
		UIImage(const std::string& texture_id,
			const glm::vec2 &position = {0.0f,0.0f},
			const glm::vec2 &size = {0.0f,0.0f},
			const std::optional<SDL_FRect>& source_rect = std::nullopt,
			bool is_flipped = false
		);

		void render(engine::core::Context &context) override;

		const engine::render::Sprite &getSprite() const { return sprite_; }
		void setSprite(const engine::render::Sprite &sprite){sprite_ = sprite;}

		const std::string& getTextureId()const{return sprite_.getSourceID();}
		void setTextureId(const std::string& texture_id){sprite_.setSourceID(texture_id);}

		const std::optional<SDL_FRect>& getSourceRect()const {return sprite_.getSrcRect();}
		void setSourceRect(const std::optional<SDL_FRect>& source_rect){sprite_.setSrcRect(source_rect);}

		bool isFlip()const{return sprite_.isFlip();}
		void setFlip(bool flip){sprite_.setFlip(flip);}

	};


}



#endif //SUNNYLAND_UIIMAGE_H
