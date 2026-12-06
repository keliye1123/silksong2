
#ifndef SUNNYLAND_GAMEAPP_H
#define SUNNYLAND_GAMEAPP_H
#include <functional>
#include <memory>

#include "../scene/SceneManager.h"

struct SDL_Window;
struct SDL_Renderer;

namespace engine::resource {
    class ResourceManager;
}

namespace engine::render {
    class Camera;
    class Render;
	class TextRenderer;
}

namespace engine::input {
    class InputManager;
}

namespace engine::scene {
    class SceneManager;
}

namespace engine::physics {
    class PhysicsEngine;
}

namespace engine::audio {
	class AudioPlayer;
}
namespace engine::core {

    class Context;
    class Timer;
    class Config;
	class GameState;

    class GameApp final{

     private:
        SDL_Window *window_ = nullptr;
        SDL_Renderer *renderer_ = nullptr;
        bool is_running_ = true;

    	//游戏场景设置函数，用于在运行游戏前设置初始场景（GameApp不再决定初始场景是什么）
    	std::function<void(engine::scene::SceneManager&)> scene_setup_func_;

        std::unique_ptr<Timer> timer_;
        std::unique_ptr<resource::ResourceManager> resource_manager_;
        std::unique_ptr<render::Camera> camera_;
        std::unique_ptr<render::Render> render_;
    	std::unique_ptr<render::TextRenderer> text_renderer_;
    	std::unique_ptr<Config> config_;
        std::unique_ptr<input::InputManager> input_manager_;

    	std::unique_ptr<audio::AudioPlayer> audio_player_;
    	//未来可以写个播放器管理器，管理多个播放器
    	//TODO

    	std::unique_ptr<GameState> game_state_;
        std::unique_ptr<Context> context_;
        std::unique_ptr<scene::SceneManager> scene_manager_;
        std::unique_ptr<physics::PhysicsEngine> physics_engine_;

    public:
        GameApp();
        ~GameApp();
        GameApp(const GameApp&) = delete;
        GameApp& operator=(const GameApp&) = delete;
        GameApp(GameApp&&) = delete;
        GameApp& operator=(GameApp&&) = delete;

		void registerSceneSetup(std::function<void(engine::scene::SceneManager&)> func);

        void run();


    private:
        bool initConfig();
        bool initSDL();
        bool initTime();
        bool initResourceManager();
        bool initCamera();
        bool initRender();
    	bool initTextRenderer();
        bool initInputManager();
        bool initPhysicsEngine();
    	bool initAudioPlayer();
    	bool initGameState();
        bool initContext();
        bool initSceneManager();


        [[nodiscard]] bool init();
        void handleEvents();
        void update(float dt);
        void render();
        void clean();

    };

}




#endif //SUNNYLAND_GAMEAPP_H
