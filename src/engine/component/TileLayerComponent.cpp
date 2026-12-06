//
// Created by 25738 on 2026/11/5.
//

#include "TileLayerComponent.h"

#include <spdlog/spdlog.h>

#include "../core/Context.h"
#include "../render/Render.h"

namespace engine::component {
    TileLayerComponent::TileLayerComponent(core::Context* context,glm::ivec2 tile_size, glm::ivec2 map_size, std::vector<TileInfo> &&tiles)
        :
    tile_size_(tile_size),
    map_size_(map_size),
    tiles_(std::move(tiles))
    {
        context_ = context;

        if (tiles_.size() != map_size_.x*map_size_.y) {
            spdlog::error("TileLayerComponent:地图尺寸与瓦片数量大小不匹配");
            tiles_.clear();
            map_size_ = glm::ivec2(0);
        }
        spdlog::trace("TileLayerComponent构造成功");
    }

    const TileInfo * TileLayerComponent::getTileInfoAt(glm::ivec2 pos) const {
        if (pos.x < 0 || pos.x >= map_size_.x || pos.y < 0 || pos.y >= map_size_.y) {
            spdlog::warn("TileLayerComponent: 瓦片坐标越界： ({}, {})",pos.x,pos.y);
            return nullptr;
        }
        size_t index = static_cast<size_t>(pos.y * map_size_.x + pos.x);
        // 瓦片索引不能越界
        if (index < tiles_.size()) {
            return &tiles_[index];
        }
        spdlog::warn("TileLayerComponent: 瓦片索引越界: {}", index);
        return nullptr;
    }

    TileType TileLayerComponent::getTileTypeAt(glm::ivec2 pos) const {
        const TileInfo* info = getTileInfoAt(pos);
        return info ? info->type : TileType::EMPTY;
    }

    TileType TileLayerComponent::getTypeAtWorldPos(const glm::vec2 &world_pos) const {
        glm::vec2 pos = world_pos - offset_;
        int tile_x = std::floor(pos.x / tile_size_.x);
        int tile_y = std::floor(pos.y / tile_size_.y);

        return getTileTypeAt({tile_x, tile_y});
    }


    void TileLayerComponent::init() {
        if (!owner_) {
            spdlog::warn("TileLayerComponent的owner_未初始化");
        }
        spdlog::trace("TileLayerComponent初始化成功");
    }

    void TileLayerComponent::render() {
        if (tile_size_.x <= 0 || tile_size_.y <= 0) {
            return;
        }

        for (int y = 0; y < map_size_.y; y++) {
            for (int x = 0; x < map_size_.x; x++) {
                int index = y*map_size_.x + x;

                //检查瓦片的有效性
                if (index < tiles_.size() && tiles_[index].type != TileType::EMPTY) {
                    const auto& tile_info = tiles_[index];

                    //计算瓦片左上角的位置
                    glm::vec2 tile_left_top_pos = {
                        offset_.x + x*tile_size_.x,
                        offset_.y + y*tile_size_.y
                    };

                    //如果图片大小与瓦片大小不一致，调整y的坐标
                    if (tile_info.sprite.getSrcRect().has_value() && static_cast<int>(tile_info.sprite.getSrcRect()->h) != tile_size_.y) {
                        tile_left_top_pos.y -= (tile_info.sprite.getSrcRect()->h - static_cast<float>(tile_size_.y));
                    }

                    context_->getRender().drawSprite(tile_info.sprite,tile_left_top_pos);
                }
            }
        }

    }

    void TileLayerComponent::clean() {
        if (physics_engine_) {
            physics_engine_ -> unregisterCollisionLayer(this);
        }
    }
};
