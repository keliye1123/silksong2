//
// Created by 25738 on 2026/11/27.
//

#ifndef SUNNYLAND_ANIMATION_H
#define SUNNYLAND_ANIMATION_H
#include <string>
#include <vector>
#include <SDL3/SDL_rect.h>

namespace engine::render {

	struct AnimationFrame {
		SDL_FRect rect;
		float duration;
	};

	class Animation {

	private:
		std::string name_;
		std::vector<AnimationFrame> frames_;
		float total_duration_ = 0;
		bool loop_ = true;

	public:
		Animation(std::string  name = "default",bool loop = true);
		~Animation() = default;

		Animation(const Animation&) = delete;
		Animation(Animation&&) = delete;
		Animation& operator=(const Animation&) = delete;
		Animation& operator=(Animation&&) = delete;

		void addFrame(const SDL_FRect& rect,float duration);

		[[nodiscard]] const AnimationFrame& getFrame(float time) const;

		[[nodiscard]] const std::string& getName() const{return name_;}
		[[nodiscard]] const std::vector<AnimationFrame>& getFrames() const{return frames_;}
		[[nodiscard]] size_t getFrameCount() const{return frames_.size();}
		[[nodiscard]] float getTotalDuration() const{return total_duration_;}
		[[nodiscard]] bool isLoop() const{return loop_;}
		[[nodiscard]] bool isEmpty() const{return frames_.empty();}

		void setName(const std::string& name){name_ = name;}
		void setLoop(bool loop){loop_ = loop;}
	};


}




#endif //SUNNYLAND_ANIMATION_H
