//
// Created by 25738 on 2026/11/2.
//

#include "Scene.h"
#include "SceneManager.h"

#include <spdlog/spdlog.h>
#include "../core/Context.h"
#include "../core/GameState.h"
#include "../object/GameObject.h"
#include "../physics/PhysicsEngine.h"
#include "../render/Camera.h"
#include "../ui/UIManager.h"

namespace engine::scene {
    Scene::Scene(const std::string& name, SceneManager &scene_manager, core::Context &context)
        :scene_manager_(scene_manager),
         context_(context),
         name_(name),
		 ui_manager_(std::make_unique<ui::UIManager>()),
		 is_initialized_(false)
    {
        spdlog::trace("场景：{}构建成功",name);
    }

    Scene::~Scene() = default;

    void Scene::init() {
        is_initialized_ = true;
        spdlog::trace("场景：{}初始化成功",name_);
    }

    void Scene::update(float dt) {
        if (!is_initialized_) return;

    	//只有游戏进行中才更新物理引擎
    	if (context_.getGameState().isPlaying()) {
    		//先更新物理引擎
    		context_.getPhysicsEngine().update(dt);
    		//更新相机
    		context_.getCamera().update(dt);
    	}

        for (auto it = game_objects_.begin(); it != game_objects_.end();) {
            if (*it && !(*it) -> getNeedRemove()) {
                (*it) -> update(dt);
                ++it;
            }else {
                if (*it) {
                    (*it) -> clean();
                }
                game_objects_.erase(it);
            }
        }
		ui_manager_ -> update(dt,context_);
        processPendingAddition();
    }

    void Scene::render() {
        if (!is_initialized_) return;

        for (auto& it : game_objects_) {
            if (it) it -> render();
        }
    	ui_manager_ -> render(context_);
    }

    void Scene::handleInput() {
        if (!is_initialized_) return;

    	if (ui_manager_ -> handleInput(context_)) return;	//如果输入时间被UI处理，不再处理游戏对象输入

        for (auto it = game_objects_.begin(); it != game_objects_.end();) {
            if (*it && !(*it) -> getNeedRemove()) {
                (*it) -> handleInput();
                ++it;
            }else {
                if (*it) {
                    (*it) -> clean();
                }
                it = game_objects_.erase(it);
            }
        }

    }

    void Scene::clean() {
        if (!is_initialized_) return;
        for (auto& it : game_objects_) {
            if (it) it -> clean();
        }
        game_objects_.clear();
        is_initialized_ = false;
        spdlog::trace("场景：{}清理成功",name_);
    }

    void Scene::addGameObject(std::unique_ptr<object::GameObject> &&game_object) {
        if (game_object) game_objects_.push_back(std::move(game_object));
        else spdlog::warn("尝试向场景{}添加空对象",name_);
    }

    void Scene::safeAddGameObject(std::unique_ptr<object::GameObject> &&game_object) {
        if (game_object) pending_addition_.push_back(std::move(game_object));
        else spdlog::warn("尝试向场景{}添加空对象",name_);
    }

    void Scene::removeGameObject(object::GameObject *game_object_ptr) {
        if (!game_object_ptr) {
            spdlog::warn("尝试从场景{}'中移除一个空的游戏对象指针。", name_);
            return;
        }

        auto it = std::remove_if(game_objects_.begin(), game_objects_.end(),
            [game_object_ptr](const std::unique_ptr<object::GameObject>& p) {
                return p.get() == game_object_ptr;
            });

        if (it != game_objects_.end()) {
            (*it) -> clean();
            game_objects_.erase(it, game_objects_.end());
            spdlog::trace("场景：{}中移除游戏对象",name_);
        }else {
            spdlog::warn("场景：{}未找到移除的游戏对象",name_);
        }

    }

    void Scene::safeRemoveGameObjects(object::GameObject *game_object_ptr) {
        game_object_ptr -> setNeedRemove(true);
    }

    object::GameObject * Scene::findGameObjectByName(const std::string &name) const {
        //找到第一个符合条件的游戏对象就返回
        for (const auto& obj : game_objects_) {
            if (obj && obj->getName() ==name) {
                return obj.get();
            }
        }
        return nullptr;
    }

    void Scene::processPendingAddition() {
        for (auto& it : pending_addition_) {
            addGameObject(std::move(it));
        }
        pending_addition_.clear();
    }
}

