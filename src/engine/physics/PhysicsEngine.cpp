//
// Created by 25738 on 2026/11/10.
//

#include "PhysicsEngine.h"

#include <set>
#include <glm/common.hpp>
#include <glm/vec3.hpp>
#include <glm/detail/func_geometric.inl>

#include "../component/PhysicsComponent.h"
#include <spdlog/spdlog.h>

#include "../component/TransfromComponent.h"
#include "../component/ColliderComponent.h"
#include "../component/TileLayerComponent.h"
#include "../object/GameObject.h"
#include "collision.h"

void engine::physics::PhysicsEngine::registerComponent(component::PhysicsComponent *component) {
    components_.push_back(component);
    spdlog::trace("物理组件注册成功");
}

void engine::physics::PhysicsEngine::unregisterComponent(component::PhysicsComponent *component) {
    auto it = std::remove(components_.begin(), components_.end(), component);
    components_.erase(it, components_.end());
    spdlog::trace("物理组件销毁成功");
}

void engine::physics::PhysicsEngine::registerCollisionLayer(component::TileLayerComponent *layer) {

    layer -> setPhysicsEngine(this);

    collision_tile_layers_.push_back(layer);
    spdlog::trace("碰撞瓦片图层注册成功");
}

void engine::physics::PhysicsEngine::unregisterCollisionLayer(component::TileLayerComponent *layer) {
    auto it = std::remove(collision_tile_layers_.begin(), collision_tile_layers_.end(), layer);
    collision_tile_layers_.erase(it, collision_tile_layers_.end());
    spdlog::trace("瓦片图层销毁完成");
}


void engine::physics::PhysicsEngine::update(float dt) {
    //每帧开始先清空
    collision_pairs_.clear();
	tile_trigger_events_.clear();

    for (auto* it : components_) {
        if (!it || !it -> isEnable() ) {
            continue;
        }

        it -> resetCollisionFlags();    //重置碰撞标志

        if (it -> isUseGravity()) {
            it ->addForce(gravity_* it -> getMass());
        }

    	//TODO
        if (dt > 0.01f) break;//刚开始太大，要停一下
        it -> setVelocity(it -> getVelocity() + (it -> getForce() / it->getMass()) * dt );
        it -> clearForce();

        //处理瓦片层碰撞
        resolveTileCollisions(it, dt);

        //应用世界边界
        applyWorldBounds(it);
    }

    //处理碰撞
    checkObjectCollisions();
	//检测瓦片触发事件
	checkTileTriggers();
}

void engine::physics::PhysicsEngine::checkObjectCollisions() {
    //两层循环，遍历所有含有物理组件的GameObject
    for (int i = 0; i < components_.size(); i++) {
        auto* pc_a = components_[i];
        if (!pc_a -> isEnable() || !pc_a) continue;
        auto* obj_a = pc_a -> getOwner();
        if (!obj_a) continue;
        auto* cc_a = obj_a -> getComponent<component::ColliderComponent>();
        if (!cc_a || !cc_a -> isActive()) continue;

        for (int j = i + 1; j < components_.size(); j++) {
            auto* pc_b = components_[j];
            if (!pc_b || !pc_b -> isEnable()) continue;
            auto* obj_b = pc_b -> getOwner();
            if (!obj_b) continue;
            auto* cc_b = obj_b -> getComponent<component::ColliderComponent>();
            if (!cc_b || !cc_b -> isActive()) continue;

            if (collision::checkCollision(*cc_a, *cc_b)) {
                if (obj_a -> getTag() != "solid" && obj_b -> getTag() == "solid") {
                    resolveSolidObjectCollisions(obj_a,obj_b);
                }else if (obj_a -> getTag() == "solid" && obj_b -> getTag() != "solid") {
                    resolveSolidObjectCollisions(obj_b,obj_a);
                }else {
                    collision_pairs_.emplace_back(obj_a, obj_b);
                }
            }
        }
    }
}

void engine::physics::PhysicsEngine::resolveTileCollisions(component::PhysicsComponent *pc, float delta_time) {
    auto* obj = pc -> getOwner();
    if (!obj) return;

    auto* tc = obj -> getComponent<component::TransfromComponent>();
	if (!tc) return;

    auto* cc = obj -> getComponent<component::ColliderComponent>();


	auto ds = pc -> getVelocity() * delta_time;
	//如果没有碰撞组件或者碰撞组件未启用，直接计算移动
	if (!cc || !cc -> isActive()) {
		tc -> translate(ds);
		pc -> setVelocity(glm::clamp(pc -> getVelocity(), -max_speed_,max_speed_));
		return;
	}

	//碰撞组件为触发器不用移动
    if (cc -> isTrigger()) return;

    auto world_aabb = cc -> getWorldAABB();
    glm::vec2 obj_pos = {world_aabb.x,world_aabb.y};
    glm::vec2 obj_size = {world_aabb.w,world_aabb.h};
    if (obj_size.x <= 0.0f || obj_size.y <= 0.0f) return;

    auto tolerance = 1.0f;  //检查右边缘和下边缘时，需要减1像素

    auto new_obj_pos = obj_pos + ds;


    for (auto* layer : collision_tile_layers_) {
        if (!layer) continue;
        auto tile_size = layer -> getTileSize();

        //轴分离检测碰撞：先检查X方向
        if (ds.x > 0.0f) {
            //检测右上角和右下角
            auto right_top_x = new_obj_pos.x + obj_size.x;
            auto tile_x = static_cast<int>(floor(right_top_x / tile_size.x));
            //y方向坐标有两个，右上和右下
            auto tile_y = static_cast<int>(floor(obj_pos.y / tile_size.y));
            auto tile_type_top = layer -> getTileTypeAt({tile_x, tile_y});  //右上角瓦片类型
            auto tile_y_bottom = static_cast<int>(floor((obj_pos.y + obj_size.y - tolerance) / tile_size.y));
            auto tile_type_bottom = layer -> getTileTypeAt({tile_x, tile_y_bottom});

            if (tile_type_top == component::TileType::SOLID || tile_type_bottom == component::TileType::SOLID) {
                //撞墙速度归零，x方向移动到贴墙位置
                new_obj_pos.x = tile_x * layer -> getTileSize().x - obj_size.x;
                pc -> setVelocityX(0.0f);
                pc -> setCollidedRight(true);
            }else {
                //检测到右下角是斜坡瓦片
                auto width_right = new_obj_pos.x + obj_size.x - tile_x * tile_size.x;
                auto height_right = getTileHeightAtWidth(width_right,tile_type_bottom,tile_size);
                if (height_right > 0.0f) {
                    //如果角点y坐标 > 斜坡地面的世界y坐标
                    if (new_obj_pos.y > (tile_y_bottom + 1) * layer -> getTileSize().y - obj_size.y - height_right) {
                        new_obj_pos.y = (tile_y_bottom + 1) * layer -> getTileSize().y - obj_size.y - height_right;
                        pc -> setCollidedBelow(true);
                    }
                }
            }
        }
        else if (ds.x < 0.0f) {
            auto left_top_x = new_obj_pos.x;
            auto tile_x = static_cast<int>(floor(left_top_x / tile_size.x));

            auto tile_y = static_cast<int>(floor(obj_pos.y / tile_size.y));
            auto tile_type_top = layer -> getTileTypeAt({tile_x, tile_y});
            auto tile_y_bottom = static_cast<int>(floor((obj_pos.y + obj_size.y - tolerance) / tile_size.y));
            auto tile_type_bottom = layer -> getTileTypeAt({tile_x, tile_y_bottom});

            if (tile_type_top == component::TileType::SOLID || tile_type_bottom == component::TileType::SOLID) {
                //撞墙了，速度归零
                new_obj_pos.x = (tile_x + 1) * layer -> getTileSize().x;
                pc -> setVelocityX(0.0f);
                pc -> setCollidedLeft(true);
            }else {
                auto width_left = new_obj_pos.x - tile_x * tile_size.x;
                auto height_left = getTileHeightAtWidth(width_left,tile_type_bottom,tile_size);
                if (height_left > 0.0f) {
                    if (new_obj_pos.y > (tile_y_bottom + 1) * layer -> getTileSize().y - obj_size.y - height_left) {
                        new_obj_pos.y = (tile_y_bottom + 1) * layer -> getTileSize().y - obj_size.y - height_left;
                        pc -> setCollidedBelow(true);
                    }
                }
            }
        }

        //轴分离检测碰撞：检查Y方向
        if (ds.y > 0.0f) {
            auto bottom_left_y = new_obj_pos.y + obj_size.y;
            auto tile_y = static_cast<int>(floor(bottom_left_y / tile_size.y));

            auto tile_x = static_cast<int>(floor(obj_pos.x / tile_size.x));

            auto tile_type_left = layer -> getTileTypeAt({tile_x, tile_y});
            auto tile_x_right = static_cast<int>(floor((obj_pos.x + obj_size.x - tolerance) / tile_size.x));
            auto tile_type_right = layer -> getTileTypeAt({tile_x_right, tile_y});

            if (tile_type_left == component::TileType::SOLID || tile_type_right == component::TileType::SOLID ||
                tile_type_left == component::TileType::UNISOLID || tile_type_right == component::TileType::UNISOLID) {
                //到达地面，速度归零
                new_obj_pos.y = tile_y * layer -> getTileSize().y - obj_size.y;
                pc -> setVelocityY(0.0f);
                pc -> setCollidedBelow(true);
            }else {
                //检测斜坡瓦片（下方两个角点都要检测）
                auto width_left = obj_pos.x - tile_x * tile_size.x;
                auto width_right = obj_pos.x + obj_size.x - tile_x_right * tile_size.x;
                auto height_left = getTileHeightAtWidth(width_left,tile_type_left,tile_size);
                auto height_right = getTileHeightAtWidth(width_right,tile_type_right,tile_size);
                auto height = glm::max(height_left, height_right);
                if (height > 0.0f) {
                    if (new_obj_pos.y > (tile_y + 1) * layer -> getTileSize().y - obj_size.y - height) {
                        new_obj_pos.y = (tile_y + 1) * layer -> getTileSize().y - obj_size.y - height;
                        pc -> setVelocityY(0.0f);
                        pc -> setCollidedBelow(true);
                    }

                }
            }
        }
        else if (ds.y < 0.0f) {
            //检查顶部碰撞，需要分别测试左上和石上角
            auto top_left_y = new_obj_pos.y;
            auto tile_y = static_cast<int>(floor(top_left_y / tile_size.y));

            auto tile_x = static_cast<int>(floor(obj_pos.x / tile_size.x));
            auto tile_type_left = layer->getTileTypeAt({tile_x, tile_y});
            auto tile_x_right = static_cast<int>(floor((obj_pos.x + obj_size.x - tolerance) / tile_size.x));
            auto tile_type_right = layer->getTileTypeAt({tile_x_right, tile_y});

            if (tile_type_left == component::TileType::SOLID || tile_type_right == component::TileType::SOLID) {
                new_obj_pos.y = (tile_y + 1) * layer -> getTileSize().y;
                pc -> setVelocityY(0.0f);
                pc -> setCollidedAbove(true);
            }
        }

    }

    tc -> translate(new_obj_pos - obj_pos);
    pc -> setVelocity(glm::clamp(pc -> getVelocity(), -max_speed_, max_speed_));
}

void engine::physics::PhysicsEngine::resolveSolidObjectCollisions(object::GameObject *move_obj,
    object::GameObject *solid_obj) {

    auto* move_tc = move_obj -> getComponent<component::TransfromComponent>();
    auto* move_pc = move_obj -> getComponent<component::PhysicsComponent>();
    auto* move_cc = move_obj -> getComponent<component::ColliderComponent>();
    auto* solid_cc = solid_obj -> getComponent<component::ColliderComponent>();

    auto move_aabb = move_cc -> getWorldAABB();
    auto solid_aabb = solid_cc -> getWorldAABB();

    //使用最小平移向量解决碰撞问题
    glm::vec2 move_center = {move_aabb.x + move_aabb.w/2.0f,move_aabb.y + move_aabb.h/2.0f};
    glm::vec2 solid_center = {solid_aabb.x + solid_aabb.w/2.0f,solid_aabb.y + solid_aabb.h/2.0f};
    //计算两个包围盒的重叠部分
    auto overlap = glm::vec2((move_aabb.w + solid_aabb.w) / 2.0f,(move_aabb.h + solid_aabb.h) / 2.0f) - glm::abs(move_center - solid_center);
    if (overlap.x < overlap.y) {
        //移动物体在左边
        if (move_center.x < solid_center.x) {
            move_tc -> translate(glm::vec2(-overlap.x,0.0f));
            //速度归零
            if (move_pc -> getVelocity().x > 0.0f) {
                move_pc -> setVelocityX(0);
                move_pc -> setCollidedRight(true);
            }
        }else {
            move_tc -> translate(glm::vec2(overlap.x,0.0f));
            if (move_pc -> getVelocity().x < 0.0f) {
                move_pc -> setVelocityX(0);
                move_pc -> setCollidedLeft(true);
            }
        }

    }else {
        if (move_center.y < solid_center.y) {
            //移动物体在上方
            move_tc -> translate(glm::vec2(0.0f,-overlap.y));
            if (move_pc -> getVelocity().y > 0.0f) {
                move_pc -> setVelocityY(0);
                move_pc -> setCollidedBelow(true);
            }
        }else {
            move_tc -> translate(glm::vec2(0.0f,overlap.y));
            if (move_pc -> getVelocity().y < 0.0f) {
                move_pc -> setVelocityY(0);
                move_pc -> setCollidedAbove(true);
            }
        }
    }

}

float engine::physics::PhysicsEngine::getTileHeightAtWidth(float width, component::TileType type, glm::vec2 tile_size) {
    auto rel_x = glm::clamp(width / tile_size.x, 0.0f, 1.0f);
    switch (type) {
        case component::TileType::SLOPE_0_1:
            return rel_x * tile_size.y;
        case component::TileType::SLOPE_0_2:
            return rel_x * tile_size.y * 0.5f;
        case component::TileType::SLOPE_2_1:
            return rel_x * tile_size.y * 0.5f + tile_size.y * 0.5f;
        case component::TileType::SLOPE_1_0:
            return (1 - rel_x) * tile_size.y;
        case component::TileType::SLOPE_2_0:
            return (1 - rel_x) * tile_size.y * 0.5f;
        case component::TileType::SLOPE_1_2:
            return (1 - rel_x) * tile_size.y * 0.5f + tile_size.y * 0.5f;
        default:
            return 0.0f;//默认返回0没有斜坡
    }
}

void engine::physics::PhysicsEngine::applyWorldBounds(component::PhysicsComponent *pc) {
    auto* obj = pc -> getOwner();
	if (!obj) return;
    auto* cc = obj -> getComponent<component::ColliderComponent>();
	if (!cc) return;
    auto* tc = obj -> getComponent<component::TransfromComponent>();
	if (!tc) return;

    auto world_aabb = cc -> getWorldAABB();
    glm::vec2 obj_pos = {world_aabb.x,world_aabb.y};
    glm::vec2 obj_size = {world_aabb.w,world_aabb.h};

    //检查左边界
    if (world_bounds_.has_value() && obj_pos.x < world_bounds_ -> x) {
        pc -> setVelocityX(0.0f);
        obj_pos.x = world_bounds_ -> x;
    }
    //检查上边界
    if (world_bounds_.has_value() && obj_pos.y < world_bounds_ -> y) {
        pc -> setVelocityY(0.0f);
        obj_pos.y = world_bounds_ -> y;
    }
    //检查右边界
    if (world_bounds_.has_value() && obj_pos.x + obj_size.x > world_bounds_ -> x + world_bounds_ -> w) {
        pc -> setVelocityX(0.0f);
        obj_pos.x = world_bounds_ -> x + world_bounds_ -> w - obj_size.x;
    }
    //检查下边界
    // if (obj_pos.y > world_bounds_ -> y + world_bounds_ -> h) {
    //     pc -> setVelocityY(0.0f);
    //     obj_pos.y = world_bounds_ -> y + world_bounds_ -> h - obj_size.y;
    // }

    //更新物体位置
    tc -> translate(obj_pos - glm::vec2(world_aabb.x, world_aabb.y));
}

void engine::physics::PhysicsEngine::checkTileTriggers() {
	for (auto* pc : components_) {
		if (!pc || !pc -> isEnable()) continue;
		auto* obj = pc -> getOwner();
		if (!obj) continue;
		auto* cc = obj -> getComponent<component::ColliderComponent>();
		if (!cc || !cc -> isActive() || cc -> isTrigger()) continue;

		//获取物体的世界坐标AABB
		auto world_aabb = cc -> getWorldAABB();

		//使用set来跟踪循环遍历中已经触发过的瓦片类型，防止重复添加
		std::set<engine::component::TileType> triggers_set;

		//遍历所有注册的碰撞瓦片层分别进行检测
		for (auto* layer : collision_tile_layers_) {
			if (!layer) continue;
			auto tile_size = layer -> getTileSize();
			constexpr float tolerance = 1.0f;
			//获取瓦片坐标范围
			auto start_x = static_cast<int>(floor(world_aabb.x / tile_size.x));
			auto end_x = static_cast<int>(ceil((world_aabb.x + world_aabb.w - tolerance) / tile_size.x));
			auto start_y = static_cast<int>(floor(world_aabb.y / tile_size.y));
			auto end_y = static_cast<int>(ceil((world_aabb.y + world_aabb.h - tolerance) / tile_size.y));

			//遍历瓦片坐标范围进行检测
			for (int x = start_x;x < end_x;x++) {
				for (int y = start_y;y < end_y;y++) {
					auto tile_type = layer ->getTileTypeAt({x,y});
					if (tile_type == component::TileType::HAZARD) {
						triggers_set.insert(tile_type);
					}
					//梯子类型不必记录到时间容器，物理引擎自己处理
					else if (tile_type == engine::component::TileType::LADDER) {
						pc -> setCollidedLadder(true);
					}
				}
			}
			//遍历触发事件，添加到tile_trigger_events
			for (const auto& type : triggers_set) {
				tile_trigger_events_.emplace_back(obj,type);
				spdlog::trace("tile_trigger_events中添加了GameObject:{}和瓦片触发器：{}",obj -> getName(),static_cast<int>(type));
			}

		}



	}
}
