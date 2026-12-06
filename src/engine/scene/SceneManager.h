//
// Created by 25738 on 2026/11/2.
//

#ifndef SUNNYLAND_SCENEMANAGER_H
#define SUNNYLAND_SCENEMANAGER_H
#include <memory>
#include <vector>

namespace engine::core {
    class Context;
}

namespace engine::scene {
    class Scene;

    class SceneManager final{

    private:
        core::Context& context_;
        std::vector<std::unique_ptr<Scene>> scene_stack_;
        enum class PendingAction { None, Push, Pop, Replace };
        PendingAction pending_action_ = PendingAction::None;
        std::unique_ptr<Scene> pending_scene_;

    public:
        explicit SceneManager(core::Context& context);
        ~SceneManager();

        SceneManager(const SceneManager&) = delete;
        SceneManager& operator=(const SceneManager&) = delete;
        SceneManager(SceneManager&&) = delete;
        SceneManager& operator=(SceneManager&&) = delete;

        // 延时切换场景
        void requestPushScene(std::unique_ptr<Scene>&& scene);
        void requestPopScene();
        void requestReplaceScene(std::unique_ptr<Scene>&& scene);

        // getters
        [[nodiscard]] Scene* getCurrentScene() const;
        [[nodiscard]] core::Context& getContext() const { return context_; }

        //核心循环函数
        void update(float dt);
        void render();
        void handleInput();
        void clean();

    private:
        void processPendingActions();
        // 直接切换场景
        void pushScene(std::unique_ptr<Scene>&& scene);
        void popScene();
        void replaceScene(std::unique_ptr<Scene>&& scene);
    };

}




#endif //SUNNYLAND_SCENEMANAGER_H
