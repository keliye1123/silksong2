//
// Created by 25738 on 2026/10/30.
//

#ifndef SUNNYLAND_CONTEXT_H
#define SUNNYLAND_CONTEXT_H

namespace engine::input {
    class InputManager;
}

namespace engine::render {
    class Camera;
    class Render;
	class TextRenderer;
}

namespace engine::resource {
    class ResourceManager;
}

namespace engine::physics {
    class PhysicsEngine;
}

namespace engine::audio {
	class AudioPlayer;
}

namespace engine::core {
	class GameState;

    class Context final {

    private:
        input::InputManager& inputManager_;
        render::Render& render_;
        render::Camera& camera_;
    	render::TextRenderer& textRenderer_;
        resource::ResourceManager& resourceManager_;
        physics::PhysicsEngine& physicsEngine_;
    	audio::AudioPlayer& audioPlayer_;
    	core::GameState& gameState_;

    public:
        explicit Context(input::InputManager& inputManager, render::Render& render,render::Camera& camera,render::TextRenderer& text_renderer ,resource::ResourceManager& resourceManager,physics::PhysicsEngine& physicsEngine,
        	audio::AudioPlayer& audioPlayer,core::GameState& gameState);

        Context(Context&& context) = delete;
        Context(const Context&) = delete;
        Context& operator=(const Context&) = delete;
        Context& operator=(const Context&&) = delete;

        [[nodiscard]] input::InputManager& getInputManager()const {return inputManager_;}
        [[nodiscard]] render::Render& getRender()const{return render_;}
        [[nodiscard]] render::Camera& getCamera()const{return camera_;}
    	[[nodiscard]] render::TextRenderer& getTextRenderer()const{return textRenderer_;}
    	[[nodiscard]] resource::ResourceManager& getResourceManager()const{return resourceManager_;}
        [[nodiscard]] physics::PhysicsEngine& getPhysicsEngine()const{return physicsEngine_;}
    	[[nodiscard]] audio::AudioPlayer& getAudioPlayer()const{return audioPlayer_;}
		[[nodiscard]] core::GameState& getGameState()const{return gameState_;}
    };



}



#endif //SUNNYLAND_CONTEXT_H
