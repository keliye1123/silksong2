//
// Created by 25738 on 2026/10/29.
//

#ifndef SUNNYLAND_GAMEOBJECT_H
#define SUNNYLAND_GAMEOBJECT_H
#include <memory>
#include <string>
#include <typeindex>
#include <unordered_map>
#include <spdlog/spdlog.h>
#include "../component/TransfromComponent.h"


namespace engine::component {
    class Component;
}

namespace engine::object {

    class GameObject {

    protected:
        std::string name_;
        std::string tag_;
        std::unordered_map<std::type_index,std::unique_ptr<component::Component>> components_;
        bool need_remove_ = false;

    public:

        GameObject(const std::string& name = "",const std::string& tag = "");

        GameObject(const GameObject& other) = delete;
        GameObject(GameObject&& other) = delete;
        GameObject& operator=(const GameObject& other) = delete;
        GameObject& operator=(GameObject&& other) = delete;

        void setName(const std::string& name){name_ = name;}
        void setTag(const std::string& tag){tag_ = tag;}
        void setNeedRemove(bool needRemove){need_remove_ = needRemove;}
        std::string getName() const{return name_;}
        std::string getTag() const{return tag_;}
        bool getNeedRemove() const{return need_remove_;}
        int getSize() const{return components_.size();}

        void update(float dt);
        void render();
        void clean();
        void handleInput();

        template<typename T, typename... Args>
        T* addComponent(Args&&... args) {
            //检查组件是否合法
            static_assert(std::is_base_of<component::Component, T>::value,"T必须继承自Component");

            auto type_index = std::type_index(typeid(T));
            if (haveComponent<T>()) {
                return getComponent<T>();
            }

            auto newComponent = std::make_unique<T>(std::forward<Args>(args)...);
            T* ptr = newComponent.get();
            newComponent -> setOwner(this);
            components_[type_index] = std::move(newComponent);
            ptr -> init();
            spdlog::debug("Adding Component {} to GameObject:{}", typeid(T).name(), name_);
            return ptr;
        }

        template<typename T>
        bool haveComponent() const{
            static_assert(std::is_base_of<component::Component, T>::value,"T必须继承自Component");
            return components_.contains(std::type_index(typeid(T)));
        }

        template<typename T>
        T* getComponent() const{
            static_assert(std::is_base_of<component::Component, T>::value,"T必须继承自Component");
            auto type_index = std::type_index(typeid(T));
            auto iter = components_.find(type_index);
            if (iter != components_.end()) {
                return static_cast<T*>(iter->second.get());
            }
            return nullptr;
        }

        template<typename T>
        void removeComponent() {
            static_assert(std::is_base_of<component::Component, T>::value,"T必须继承自Component");
            auto type_index = std::type_index(typeid(T));
            auto iter = components_.find(type_index);
            if (iter != components_.end()) {
                iter->second -> clean();
                components_.erase(iter);
            }
        }


    };

}




#endif //SUNNYLAND_GAMEOBJECT_H
