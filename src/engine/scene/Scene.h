//
// Created by 25738 on 2026/11/2.
//

#ifndef SUNNYLAND_SCENE_H
#define SUNNYLAND_SCENE_H
#include <memory>
#include <string>
#include <vector>

namespace engine::core {
    class Context;
}

namespace engine::ui {
	class UIManager;
}

namespace engine::object {
    class GameObject;
}

namespace engine::scene {

    class SceneManager;

    class Scene {

    protected:
        std::string name_;
        SceneManager& scene_manager_;
        core::Context& context_;
    	std::unique_ptr<engine::ui::UIManager> ui_manager_;

        bool is_initialized_ = false;
        std::vector<std::unique_ptr<object::GameObject>> game_objects_;
        std::vector<std::unique_ptr<object::GameObject>> pending_addition_;


    public:
        Scene(const std::string& name,SceneManager& scene_manager, core::Context& context);

        virtual ~Scene();   //基类必须声明析构函数才能让派生类的析构函数被正确调用
                            //析构函数必须写在cpp，否则要引入GameObject的头文件
        Scene(const Scene&) = delete;
        Scene& operator=(const Scene&) = delete;
        Scene(Scene&&) = delete;
        Scene& operator=(Scene&&) = delete;

        virtual void init();
        virtual void update(float dt);
        virtual void render();
        virtual void handleInput();
        virtual void clean();

        virtual void addGameObject(std::unique_ptr<object::GameObject>&& game_object);
        virtual void safeAddGameObject(std::unique_ptr<object::GameObject>&& game_object);
        virtual void removeGameObject(object::GameObject* game_object_ptr);
        virtual void safeRemoveGameObjects(object::GameObject* game_object_ptr);

        [[nodiscard]] const std::vector<std::unique_ptr<object::GameObject>>& getGameObjects() const{return game_objects_;}
        [[nodiscard]] object::GameObject* findGameObjectByName(const std::string& name) const;

        // getters and setters
        void setName(const std::string& name) { name_ = name; }
        [[nodiscard]] core::Context& getContext() const {return context_;}
        [[nodiscard]] const std::string& getName() const { return name_; }
        void setInitialized(bool initialized) { is_initialized_ = initialized; }
        [[nodiscard]] bool isInitialized() const { return is_initialized_; }

    protected:
        void processPendingAddition();
    };

}




#endif //SUNNYLAND_SCENE_H
