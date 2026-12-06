//
// Created by 25738 on 2026/11/10.
//

#ifndef SUNNYLAND_PHYSICSENGINE_H
#define SUNNYLAND_PHYSICSENGINE_H
#include <optional>
#include <vector>
#include <glm/vec2.hpp>
#include <SDL3/SDL_rect.h>

namespace engine::component {
    enum class TileType;
    class PhysicsComponent;
    class TileLayerComponent;
}
namespace engine::object {
    class GameObject;
}

namespace engine::physics {

    class PhysicsEngine final {

    private:
        std::vector<component::PhysicsComponent*> components_;
        std::vector<component::TileLayerComponent*> collision_tile_layers_;
        glm::vec2 gravity_ = glm::vec2(0.0f, 980.0f);   //每100像素对应1m
        float max_speed_ = 500.0f;
        std::optional<SDL_FRect> world_bounds_; //世界边界，限制物体移动范围

        //碰撞对
        std::vector<std::pair<object::GameObject*,object::GameObject*>> collision_pairs_;
		//物体与瓦片的碰撞对
    	std::vector<std::pair<object::GameObject*,engine::component::TileType>> tile_trigger_events_;
    public:
        PhysicsEngine() = default;

        PhysicsEngine(const PhysicsEngine&) = delete;
        PhysicsEngine(PhysicsEngine&&) = delete;
        PhysicsEngine& operator=(const PhysicsEngine&) = delete;
        PhysicsEngine& operator=(PhysicsEngine&&) = delete;

        void registerComponent(component::PhysicsComponent* component);
        void unregisterComponent(component::PhysicsComponent* component);

        //如果瓦片层需要进行碰撞检测则注册
        void registerCollisionLayer(component::TileLayerComponent* layer);
        void unregisterCollisionLayer(component::TileLayerComponent* layer);

        void update(float dt);
        void checkObjectCollisions();

        //检测并处理游戏对象与瓦片之间的碰撞
        void resolveTileCollisions(component::PhysicsComponent* pc,float delta_time);
        //检查并处理可移动物体与SOLID物体的碰撞
        void resolveSolidObjectCollisions(object::GameObject* move_obj,object::GameObject* solid_obj);

        void setGravity(glm::vec2 gravity){gravity_ = gravity;}
        [[nodiscard]] glm::vec2 getGravity()const{return gravity_;}
        void setMaxSpeed(float max_speed){max_speed_ = max_speed;}
        [[nodiscard]] float getMaxSpeed()const{return max_speed_;}
        void setWorldBounds(const SDL_FRect& rect){world_bounds_ = rect;}
        [[nodiscard]] std::optional<SDL_FRect> getWorldBounds()const{return world_bounds_;}

        std::vector<std::pair<object::GameObject*,object::GameObject*>> getCollisionPairs(){return collision_pairs_;}
    	std::vector<std::pair<object::GameObject*,engine::component::TileType>> getTileTriggerEvents(){return tile_trigger_events_;}

    private:
        float getTileHeightAtWidth(float width,component::TileType type,glm::vec2 tile_size);

        void applyWorldBounds(component::PhysicsComponent* pc);

    	//检测游戏对象与特殊瓦片碰撞函数
    	void checkTileTriggers();
    };


}



#endif //SUNNYLAND_PHYSICSENGINE_H
