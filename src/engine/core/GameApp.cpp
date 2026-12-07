
#include "GameApp.h"
#include "Timer.h"
#include "Config.h"
#include "../resource/ResourceManager.h"
#include "../render/Camera.h"
#include "../render/Render.h"
#include "../render/TextRenderer.h"
#include "../input/InputManager.h"
#include "../object/GameObject.h"
#include "../scene/SceneManager.h"
#include "../audio/AudioPlayer.h"
#include "Context.h"
#include <SDL3/SDL.h>
#include <spdlog/spdlog.h>

#include "GameState.h"
#include "../physics/PhysicsEngine.h"

namespace engine::core {

    GameApp::GameApp() = default;

    GameApp::~GameApp() {
        if (is_running_) {
            spdlog::warn("GameApp被销毁时没有显式关闭，现在关闭");
            clean();
        }
    	audio_player_.reset();
    	MIX_Quit();
    	SDL_Quit();
    	spdlog::trace("Mix退出成功");
    }

    void GameApp::registerSceneSetup(std::function<void(engine::scene::SceneManager &)> func) {
    	scene_setup_func_ = std::move(func);
    }

    void GameApp::run() {
        if (!init()) {
            spdlog::error("初始化失败，关闭");
            return;
        }

        while (is_running_) {
            timer_ -> update();
            input_manager_->update();

            handleEvents();
        	
            update(timer_ -> getDeltaTime());

            render();
            
        }

        clean();
    }

    bool GameApp::initConfig() {
        try {
            config_ = std::make_unique<Config>("../assets/config.json");
        }catch (std::exception& e) {
            spdlog::error("初始化配置失败：{}",e.what());
            return false;
        }
        return true;
    }

    bool GameApp::initSDL() {
        if (!SDL_Init(SDL_INIT_AUDIO | SDL_INIT_VIDEO)) {
            spdlog::warn("SDL_Init失败");
            return false;
        }

        SDL_CreateWindowAndRenderer(config_ -> windowTitle_.c_str(),config_ -> windows_width,config_ -> windows_height,SDL_WINDOW_RESIZABLE,&window_,&renderer_);
        if (!window_ || !renderer_) {
            spdlog::warn("window_或renderer_初始化失败");
            return false;
        }

    	//设置渲染器支持透明
    	SDL_SetRenderDrawBlendMode(renderer_,SDL_BLENDMODE_BLEND);

        //设置VSync(注意：VSync 开启时，驱动程序会尝试将帧率限制到显示器刷新率，有可能会覆盖我们手动设置的 target_fps)
        int vsync_mode = config_->vsync_enabled_ ? SDL_RENDERER_VSYNC_ADAPTIVE : SDL_RENDERER_VSYNC_DISABLED;
        SDL_SetRenderVSync(renderer_, vsync_mode);
        spdlog::trace("VSync 设置为: {}", config_->vsync_enabled_ ? "Enabled" : "Disabled");

        //设置逻辑分辨率
        SDL_SetRenderLogicalPresentation(renderer_,config_ -> window_logical_width,config_ -> window_logical_height,SDL_LOGICAL_PRESENTATION_LETTERBOX);
        spdlog::trace("SDL_Init成功");
        return true;
    }

    bool GameApp::initTime() {
        try {
            timer_ = std::make_unique<Timer>();
        } catch (std::exception& e) {
            spdlog::error("初始化时间管理器失败:{}",e.what());
            return false;
        }
        timer_ -> setFPS(config_ -> target_fps_);
        spdlog::trace("时间管理器初始化成功");
        return true;
    }

    bool GameApp::initResourceManager() {
        try {
            resource_manager_ = std::make_unique<resource::ResourceManager>(renderer_);
        }catch (std::exception& e) {
            spdlog::error("初始化资源管理器失败:{}",e.what());
            return false;
        }
        spdlog::trace("时间资源器初始化成功");
        return true;
    }

    bool GameApp::initCamera() {
        try {
            camera_ = std::make_unique<render::Camera>(glm::vec2{0,0},glm::vec2{config_ -> window_logical_width,config_ -> window_logical_height});
        }catch (std::exception& e) {
            spdlog::error("初始化相机失败:{}",e.what());
            return false;
        }
        spdlog::trace("相机初始化成功");
        return true;
    }

    bool GameApp::initRender() {
        try {
            render_ = std::make_unique<render::Render>(renderer_,camera_.get(),resource_manager_.get());
        }catch (std::exception& e) {
            spdlog::error("初始化渲染器失败:{}",e.what());
            return false;
        }
        spdlog::trace("渲染器初始化成功");
        return true;
    }

    bool GameApp::initTextRenderer() {
    	try {
    		text_renderer_ = std::make_unique<render::TextRenderer>(renderer_,resource_manager_.get());
    	}catch (std::exception& e) {
    		spdlog::error("文字渲染器器失败:{}",e.what());
    		return false;
    	}
    	spdlog::trace("文字渲染器初始化成功");
    	return true;
    }

    bool GameApp::initInputManager() {
        try {
            input_manager_ = std::make_unique<input::InputManager>(renderer_,config_.get());
        }catch (std::exception& e) {
            spdlog::error("初始化输入管理器失败:{}",e.what());
            return false;
        }
        spdlog::trace("输入管理器初始化成功");
        return true;
    }

    bool GameApp::initPhysicsEngine() {
        try {
            physics_engine_ = std::make_unique<physics::PhysicsEngine>();
        }catch (std::exception& e) {
            spdlog::error("初始化物理引擎失败:{}",e.what());
            return false;
        }
        spdlog::trace("物理引擎初始化成功");
        return true;
    }

    bool GameApp::initAudioPlayer() {
    	try {
    		if (!MIX_Init()) {
    			throw std::runtime_error("MIX_Init()初始化失败");
    		}
    		audio_player_ = std::make_unique<audio::AudioPlayer>(resource_manager_.get(),"播放器1");
    		//设置音量
    		audio_player_->setAllVolume(0.5f);
    	}catch (std::exception& e) {
    		spdlog::error("音乐播放器失败:{}",e.what());
    		return false;
    	}
    	spdlog::trace("音乐播放器初始化成功");
    	return true;
    }

    bool GameApp::initGameState() {
    	try {
			game_state_ = std::make_unique<GameState>(window_,renderer_);
    	}catch (std::exception& e) {
    		spdlog::error("初始化游戏状态失败:{}",e.what());
    		return false;
    	}
    	return true;
    }

    bool GameApp::initContext() {
        try {
            context_ = std::make_unique<Context>(*input_manager_, *render_,*camera_,*text_renderer_,*resource_manager_,*physics_engine_,*audio_player_,*game_state_);
        }catch (std::exception& e) {
            spdlog::error("上下文管理器失败:{}",e.what());
            return false;
        }
        spdlog::trace("上下文管理器初始化成功");
        return true;
    }

    bool GameApp::initSceneManager() {
        try {
            scene_manager_ = std::make_unique<scene::SceneManager>(*context_);
        }catch (std::exception& e) {
            spdlog::error("场景管理器失败:{}",e.what());
            return false;
        }
        spdlog::trace("场景管理器初始化成功");
        return true;
    }

    bool GameApp::init() {
        spdlog::trace("初始化 GameApp...");
        if (!scene_setup_func_) {
	        spdlog::error("未注册场景设置函数，无法初始化GameApp");
        	return false;
        }
    	if (!initConfig()) return false;
        if (!initSDL()) return false;
        if (!initTime()) return false;
        if (!initResourceManager()) return false;
        if (!initCamera()) return false;
        if (!initRender()) return false;
    	if (!initTextRenderer()) return false;
        if (!initInputManager()) return false;
        if (!initPhysicsEngine()) return false;
    	if (!initAudioPlayer()) return false;
		if (!initGameState()) return false;
    	if (!initContext()) return false;
        if (!initSceneManager()) return false;

       //调用场景设置函数（创建第一个场景并压入栈）
    	scene_setup_func_(*scene_manager_);

        is_running_ = true;
        spdlog::trace("成功初始化GameApp");
        return true;
    }

    void GameApp::handleEvents() {
        if (input_manager_ -> shouldQuit()) {
            spdlog::trace("GameAPP收到InputManager的移除指令");
            is_running_ = false;
            return;
        }
        scene_manager_ -> handleInput();
    }

    void GameApp::update(float dt) {
        scene_manager_ -> update(dt);
    }

    void GameApp::render() {

        SDL_SetRenderDrawColorFloat(renderer_,0,0,0,1);
        SDL_RenderClear(renderer_);

        scene_manager_ -> render();

        SDL_RenderPresent(renderer_);
    }

    void GameApp::clean() {
        scene_manager_ -> clean();

    	resource_manager_.reset();
        if (window_) {
            SDL_DestroyWindow(window_);
            window_ = nullptr;
        }

        if (renderer_) {
            SDL_DestroyRenderer(renderer_);
            renderer_ = nullptr;
        }

        is_running_ = false;
    }







}
