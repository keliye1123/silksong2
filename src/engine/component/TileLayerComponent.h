//
// Created by 25738 on 2026/11/5.
//

#ifndef SUNNYLAND_TILELAYERCOMPONENT_H
#define SUNNYLAND_TILELAYERCOMPONENT_H

#include <vector>
#include <glm/vec2.hpp>

#include "Component.h"
#include "../render/Sprite.h"
#include "../physics/PhysicsEngine.h"

namespace engine::component {

    enum class TileType {
        EMPTY,
        NORMAL,
        SOLID,
        UNISOLID,   //单向静止瓦片
        SLOPE_0_1,  //斜坡瓦片 左0 右1
        SLOPE_1_0,
        SLOPE_0_2,  //斜坡瓦片 左0 右1/2
        SLOPE_2_1,
        SLOPE_1_2,
        SLOPE_2_0,
    	HAZARD,
    	LADDER
    };

    struct TileInfo {
        render::Sprite sprite;
        TileType type;
        TileInfo(render::Sprite s = render::Sprite(),TileType t = TileType::EMPTY) : sprite(std::move(s)), type(t) {};
    };

    class TileLayerComponent final: public Component{
        friend object::GameObject;
    private:
        glm::ivec2 tile_size_;          //单个瓦片的尺寸
        glm::ivec2 map_size_;           //地图尺寸，瓦片数量
        std::vector<TileInfo> tiles_;   //存储所有瓦片信息
        glm::vec2 offset_ = glm::vec2(0,0);

        bool is_hidden_ = false;
        physics::PhysicsEngine* physics_engine_ = nullptr;

    public:
        TileLayerComponent() = default;

        explicit TileLayerComponent(core::Context* context,glm::ivec2 tile_size,glm::ivec2 map_size,std::vector<TileInfo>&& tiles);

        //根据位置坐标点获得瓦片数据
        [[nodiscard]] const TileInfo* getTileInfoAt(glm::ivec2 pos) const;

        //根据坐标获得瓦片类型
        [[nodiscard]] TileType getTileTypeAt(glm::ivec2 pos) const;

        //根据像素位置坐标点获得瓦片数据
         [[nodiscard]] TileType getTypeAtWorldPos(const glm::vec2& world_pos) const;

        [[nodiscard]] glm::ivec2 getTileSize() const{return tile_size_;}
        [[nodiscard]] glm::ivec2 getMapSize() const{return map_size_;}
        [[nodiscard]] glm::vec2 getWorldSize() const{return {map_size_.x * tile_size_.x,map_size_.y * tile_size_.y};}
        [[nodiscard]] const std::vector<TileInfo>& getTiles() const{return tiles_;}
        [[nodiscard]] const glm::vec2& getOffset() const{return offset_;}
        [[nodiscard]] bool isHidden() const{return is_hidden_;}

        void setHidden(bool hidden){is_hidden_ = hidden;}
        void setOffset(glm::vec2 offset){offset_ = offset;}
        void setPhysicsEngine(physics::PhysicsEngine* physics_engine){physics_engine_ = physics_engine;}

        void init() override;

    private:
        void update(float dt) override{}
        void handleInput() override{}
        void render() override;
        void clean() override;
    };
}




#endif //SUNNYLAND_TILELAYERCOMPONENT_H
