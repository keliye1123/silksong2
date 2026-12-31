//
// Created by 25738 on 2026/11/3.
//

#include "LevelLoader.h"

#include <fstream>
#include <spdlog/spdlog.h>
#include <glm/vec2.hpp>
#include "Scene.h"
#include "../component/ColliderComponent.h"
#include "../component/HealthComponent.h"
#include "../object/GameObject.h"
#include "../component/ParallaxComponent.h"
#include "../component/ParticleComponent.h"
#include "../component/SpriteComponent.h"
#include "../core/Context.h"
#include "../physics/Collider.h"
#include "../render/Animation.h"

engine::scene::LevelLoader::LevelLoader() = default;

engine::scene::LevelLoader::~LevelLoader() = default;

bool engine::scene::LevelLoader::levelLoader(const std::string &map_path, Scene &scene) {

    //1.加载json文件
    std::ifstream file(map_path);
    if (!file.is_open()) {
        spdlog::error("无法打开关卡文件；{}", map_path);
        return false;
    }

    //2.读取json文件
    nlohmann::json json_data;
    try {
        file >> json_data;
    }catch (const nlohmann::json::exception& e) {
        spdlog::error("解析JSON数据失败：{}",e.what());
        return false;
    }

    //3.获取地图基本信息（名称，地图尺寸，瓦片尺寸）
    map_path_ = map_path;
    map_size_ = glm::ivec2(json_data.value("width",0),json_data.value("height",0));
    tile_size_ = glm::ivec2(json_data.value("tilewidth",0),json_data.value("tileheight",0));


    //4.加载tileset数据（图块集数据）
    if (json_data.contains("tilesets") && json_data["tilesets"].is_array()) {
        for (const auto& tileset_json : json_data["tilesets"]) {
            if (!tileset_json.contains("source") || !tileset_json["source"].is_string() ||
                !tileset_json.contains("firstgid") || !tileset_json["firstgid"].is_number_integer()) {
               spdlog::error("tilesets对象缺少有效的source或者firstgid");
                continue;
            }
            auto tileset_path = resolvePath(tileset_json["source"],map_path_);
            auto firstgid = tileset_json["firstgid"];
            loadTileset(tileset_path,firstgid);
        }
    }

    //5.加载图层数据
    if (!json_data.contains("layers") || !json_data["layers"].is_array()) {
        spdlog::error("地图文件：{}中缺少或无效的layers数组",map_path_);
        return false;
    }

    for (const auto& layer_json : json_data["layers"]) {
        std::string layer_type = layer_json.value("type","none");
        if (!layer_json.value("visible",true)) {
            spdlog::info("图层：{}不可见，跳过加载",layer_json.value("name","Unnamed"));
            continue;
        }

        if (layer_type == "imagelayer") {
            loadImageLayer(layer_json, scene);
        }else if (layer_type == "tilelayer") {
            loadTileLayer(layer_json, scene);
        }else if (layer_type == "objectgroup") {
            loadObjectLayer(layer_json, scene);
        }else {
            spdlog::warn("不支持图层类型：{}",layer_type);
        }
    }
    return true;
}

void engine::scene::LevelLoader::loadImageLayer(const nlohmann::json &layer_json, Scene &scene) {
    //获取纹理相对路径，自动推到"\/"
    const std::string& image_path = layer_json.value("image","");
    if (image_path.empty()) {
        spdlog::error("图层：{}缺少image属性。",layer_json.value("name","Unnamed"));
        return;
    }

    auto texture_id = resolvePath(image_path,map_path_);

    spdlog::error("{}",texture_id);
    //获取图层偏移量（json中没有则代表未设置，给默认值即可）
    const glm::vec2 offset = glm::vec2(layer_json.value("offsetx", 0.0f), layer_json.value("offsety", 0.0f));
    //获取视差因子及重复标志
    const glm::vec2 scroll_factor = glm::vec2(layer_json.value("parallaxx", 1.0f), layer_json.value("parallaxy", 1.0f));
    const glm::bvec2 repeat = glm::bvec2(layer_json.value("repeatx", false), layer_json.value("repeaty", false));
    //获取图层名称
    const std::string& layer_name = layer_json.value("name", "Unnamed");

    //创建游戏对象
    auto game_object = std::make_unique<object::GameObject>(layer_name);
    game_object -> addComponent<component::TransfromComponent>(&scene.getContext(),offset);
    game_object -> addComponent<component::ParallaxComponent>(&scene.getContext(),texture_id,scroll_factor,repeat);

    scene.addGameObject(std::move(game_object));
    spdlog::info("加载图层：{}完成",layer_name);
}

void engine::scene::LevelLoader::loadTileLayer(const nlohmann::json &layer_json, Scene &scene) {

    if (!layer_json.contains("data") || !layer_json["data"].is_array()) {
        spdlog::error("图层：{}缺少data属性",layer_json.value("name","Unnamed"));
        return;
    }

    //准备tileInfo vector (瓦片数量 = 地图宽度*高度)
    std::vector<component::TileInfo> tiles;
    tiles.reserve(map_size_.x*map_size_.y);

    //获取瓦片数据（）瓦片ID列表
    const auto& data  =layer_json["data"];

    //根据id获取必要信息，并依次填充 tileInfo vector
    for (const auto & gid: data) {
        tiles.push_back(getTileInByGid(gid,false));
    }

    //获取图层名称
    const std::string& layer_name = layer_json.value("name", "Unnamed");
    //创建游戏对象
    auto game_object = std::make_unique<object::GameObject>(layer_name);
    //添加TileLayer组件
    game_object ->  addComponent<component::TileLayerComponent>(&scene.getContext(),tile_size_,map_size_,std::move(tiles));
    //添加到场景中
    scene.addGameObject(std::move(game_object));
}

void engine::scene::LevelLoader::loadObjectLayer(const nlohmann::json &layer_json, Scene &scene) {
    if (!layer_json.contains("objects") || !layer_json["objects"].is_array()) {
        spdlog::error("对象图层：{}缺少objects属性",layer_json.value("name","Unnamed"));
        return;
    }
	//获取视差因子
	const glm::vec2& scroll_factor = glm::vec2(layer_json.value("parallaxx",1.0f),layer_json.value("parallaxy",1.0f));

    const auto& objects = layer_json["objects"];

    for (const auto & object: objects) {
    	//获取对象的透明度
    	float alpha = object.value("opacity",1.0f);

        //获取对象GID并判断是否反转
        auto gid = object.value("gid",0);
    	bool is_flip = isFlip(gid);
    	gid = gid & 0x0fffffff;//翻转标记存在高四位，去除高四位获取真正的gid;

        if (gid == 0) {	//如果gid为0表示不存在，代表自己绘制的形状
            //非矩形对象会有额外标识
        	if (object.value("point",false)) {
        		continue;	//TODO点对象处理方法
        	}else if (object.value("ellipse",false)) {
        		continue;	//TODO椭圆对象处理方法
        	}else if (object.value("polygon",false)) {
        		continue;	//TODO多边形对象处理方法
        	}else if (object.value("type","") == "ParticleEmitter") {//识别到对象为粒子发射器
        		//创建游戏对象
        		const std::string& object_name = object.value("name","Unnamed");
        		auto game_object = std::make_unique<object::GameObject>(object_name);

        		//获取位置信息
        		auto pos = glm::vec2(object.value("x",0.0f),object.value("y",0.0f));

        		//添加TransformComponent
        		game_object -> addComponent<engine::component::TransfromComponent>(&scene.getContext(),pos,glm::vec2(1.0f));

        		//获取Particle组件参数信息
        		auto texture_id = getTileProperty<std::string>(object,"particle_path_").value();
        		texture_id = getTileProperty<std::string>(object,"particle_path_").value();
        		auto angle = getTileProperty<float>(object,"angle_").value();
        		auto length = object.value("width",0.0f);
        		auto interval = getTileProperty<float>(object,"interval_").value();
        		auto max_number_of_particles = getTileProperty<float>(object,"max_number_of_particles_").value();
        		engine::component::ParticleType particle_enter_type;
        		engine::component::ParticleType particle_exit_type;
        		if (getTileProperty<std::string>(object,"particle_enter_type_").value() == "FADE") {
        			particle_enter_type = engine::component::ParticleType::FADE;
        		}else if (getTileProperty<std::string>(object,"particle_enter_type_").value() == "SCALE") {
        			particle_enter_type = engine::component::ParticleType::SCALE;
        		}else {
        			particle_enter_type = engine::component::ParticleType::NONE;
        		}
        		if (getTileProperty<std::string>(object,"particle_exit_type_").value() == "FADE") {
        			particle_exit_type = engine::component::ParticleType::FADE;
        		}else if (getTileProperty<std::string>(object,"particle_exit_type_").value() == "SCALE") {
        			particle_exit_type = engine::component::ParticleType::SCALE;
        		}else {
        			particle_exit_type = engine::component::ParticleType::NONE;
        		}
        		auto particle_enter_time = getTileProperty<float>(object,"particle_enter_time_").value();
        		auto particle_exit_time = getTileProperty<float>(object,"particle_exit_time_").value();
				auto particle_lifetime = getTileProperty<float>(object,"particle_lifetime_").value();
				auto particle_max_speed = getTileProperty<float>(object,"particle_max_speed_").value();
				auto particle_min_speed = getTileProperty<float>(object,"particle_min_speed_").value();
				auto particle_max_rotation = getTileProperty<float>(object,"particle_max_rotation_").value();
				auto particle_min_rotation = getTileProperty<float>(object,"particle_min_rotation_").value();
        		auto particle_max_scale = getTileProperty<float>(object,"particle_max_scale_").value();
        		auto particle_min_scale = getTileProperty<float>(object,"particle_min_scale_").value();

        		game_object -> addComponent<engine::component::ParticleComponent>(
        			&scene.getContext(),
        			texture_id,
        			std::nullopt,
					angle,
					length,
					interval,
					max_number_of_particles,
					particle_enter_type,
					particle_exit_type,
					particle_enter_time,
					particle_exit_time,
					particle_lifetime,
					particle_max_speed,
					particle_min_speed,
					particle_max_rotation,
					particle_min_rotation,
					particle_max_scale,
					particle_min_scale
        			);

        		//添加到场景
        		scene.addGameObject(std::move(game_object));
        	}
        	//没有标识默认矩形
        	else {
				//创建游戏对象并添加TransfromComponent组件
        		const std::string& object_name = object.value("name","Unnamed");
        		auto game_object = std::make_unique<object::GameObject>(object_name);
        		//获取Tranform组件
        		auto pos = glm::vec2(object.value("x",0.0f),object.value("y",0.0f));
        		auto dst_size = glm::vec2(object.value("width",0.0f),object.value("height",0.0f));
        		auto rotation = object.value("rotation",0.0f);
        		//添加TransformComponent
        		game_object -> addComponent<engine::component::TransfromComponent>(&scene.getContext(),pos,glm::vec2(1.0f),rotation);

        		//添加碰撞组件和物理组件
        		auto collider = std::make_unique<engine::physics::AABBCollider>(dst_size);
        		auto* cc = game_object -> addComponent<engine::component::ColliderComponent>(std::move(collider));

        		cc -> setTrigger(object.value("trigger",true));
        		//添加物理组件（不受重力）
        		game_object -> addComponent<engine::component::PhysicsComponent>(&scene.getContext().getPhysicsEngine(),cc);

        		//获取标签信息并设置
        		if (auto tag = getTileProperty<std::string>(object,"tag");tag) {
        			game_object -> setTag(tag.value());
        		}
        		//添加到场景
        		scene.addGameObject(std::move(game_object));
        	}
        }else {
        	//判断该对象所处的图块集是否为动画类
        	if (isAnimationObject(gid)) {
        		//获取图块集对象
        		auto tileset_it = tileset_data_.upper_bound(gid);
        		--tileset_it;
        		const auto& tileset = tileset_it -> second;
        		auto local_id = gid - tileset_it->first;        //获取瓦片在图块集中的局部ID

        		//判断是多图片动画集还是单图片动画集
        		if (tileset.contains("image")) {//单图片动画集合
        			const std::string file_path = tileset.value("file_path","");
        			if (file_path.empty()) {
        				spdlog::error("fileset文件：{}缺少file_path属性",tileset_it -> first);
        				return;
        			}

        			//获取图片路径
        			auto texture_id = resolvePath(tileset["image"].get<std::string>(),file_path);

        			//根据坐标确定源矩形(动画的初始位置一定为（0,0）)
        			SDL_FRect texture_rect = {
        				0.0f,
						0.0f,
						tileset.value("tilewidth",0.0f),
						tileset.value("tileheight",0.0f)
					};
        			render::Sprite sprite(texture_id,texture_rect,is_flip);
        			auto tile_type = getTileTypeById(tileset,local_id);

        			auto pos = glm::vec2(object.value("x",0.0f),object.value("y",0.0f));
        			auto dst_size = glm::vec2(object.value("width",0.0f),object.value("height",0.0f));
        			pos = glm::vec2(pos.x, pos.y - dst_size.y);
        			auto rotation = object.value("rotation",0.0f);

        			auto src_size_opt = sprite.getSrcRect();
        			if (!src_size_opt) {
        				spdlog::error("gid为：{}没有源矩形",gid);
        				continue;
        			}
        			auto src_size = glm::vec2(src_size_opt -> w,src_size_opt -> h);
        			auto scale = dst_size / src_size;

        			const std::string& object_name = object.value("name","");

        			auto game_object = std::make_unique<object::GameObject>(object_name);
        			game_object -> addComponent<component::TransfromComponent>(&scene.getContext(),pos,scale,rotation);
        			game_object -> addComponent<component::SpriteComponent>(&scene.getContext(),std::move(sprite),utils::Alignment::NONE,scroll_factor,alpha);

        			//添加ColliderComponent
        			//单图片动画以绘制区域作为碰撞盒
        			auto collider = std::make_unique<engine::physics::AABBCollider>(glm::vec2{dst_size.x,dst_size.y});
        			game_object -> addComponent<component::ColliderComponent>(std::move(collider));
        			auto* cc = game_object -> getComponent<component::ColliderComponent>();
        			cc -> setOffset(glm::vec2{0,0});

        			//添加PhysicsComponent，默认不受重力影响
        			game_object -> addComponent<component::PhysicsComponent>(&scene.getContext().getPhysicsEngine(),false);

        			//获取重力信息并设置
        			if (auto gravity = getTileProperty<bool>(object,"gravity");gravity) {
        				auto pc = game_object -> getComponent<component::PhysicsComponent>();
        				if (pc) {
        					pc -> setUseGravity(gravity.value());
        				}else {
        					spdlog::warn("对象：{}在设置重力信息时没有物理组件，请检查地图设置。",object_name);
        					game_object -> addComponent<component::PhysicsComponent>(&scene.getContext().getPhysicsEngine(),gravity.value());
        				}
        			}

        			//添加AnimationComponent
        			auto* ac = game_object -> addComponent<component::AnimationComponent>(&scene.getContext());
        			//遍历当前图块集中的tiles对象,每个对象作为一个Animation
        			//一个对象占一行
        			float y = 0;	//列坐标
        			for (const auto& animations : tileset["tiles"]) {
						//获取当前动画的名字
        				auto anim_name = getTileProperty<std::string>(animations,"animationName");
						auto isLoop = getTileProperty<bool>(animations,"loop");

        				//创建一个Animation对象
        				auto animation = std::make_unique<render::Animation>(anim_name.value(),isLoop.value());
        				//遍历数组并添加帧信息到animation对象
        				float x = 0;	//行坐标
        				for (const auto& frame : animations["animation"]) {
        					//计算源矩形
        					SDL_FRect src_rect = {
        						x*src_size.x,
								y*src_size.y,
								src_size.x,
								src_size.y
							};
        					//获取duration
        					auto duration_ms = frame.value("duration",0.0f);
        					auto duration = duration_ms / 1000.0f;
        					//添加动画帧到 Animation
        					animation -> addFrame(src_rect,duration);
        					x += 1;
        				}
        				//将 Animation对象添加到 AnimationComponent中
        				ac -> addAnimation(std::move(animation));
        				y += 1;
        			}
        			//添加到场景
        			scene.addGameObject(std::move(game_object));
        		}else {//多图片动画集
        			const std::string file_path = tileset.value("file_path","");
        			if (file_path.empty()) {
        				spdlog::error("fileset文件：{}缺少file_path属性",tileset_it -> first);
        				return;
        			}

        			auto pos = glm::vec2(object.value("x",0.0f),object.value("y",0.0f));
        			auto dst_size = glm::vec2(object.value("width",0.0f),object.value("height",0.0f));
        			pos = glm::vec2(pos.x, pos.y - dst_size.y);
        			auto rotation = object.value("rotation",0.0f);
        			auto scale = getTileProperty<float>(object,"scale");
        			const std::string& object_name = object.value("name","");

        			auto game_object = std::make_unique<object::GameObject>(object_name);
        			game_object -> addComponent<component::TransfromComponent>(&scene.getContext(),pos,glm::vec2(scale.value()),rotation);
        			game_object -> addComponent<component::SpriteComponent>(&scene.getContext(),dst_size,utils::Alignment::NONE,scroll_factor,alpha);

        			//添加ColliderComponent
        			//初始偏移量为0，碰撞矩形区域默认为绘制区域，后续动画更新后更改
        			auto collider = std::make_unique<engine::physics::AABBCollider>(glm::vec2{dst_size.x,dst_size.y});
        			game_object -> addComponent<component::ColliderComponent>(std::move(collider));
        			auto* cc = game_object -> getComponent<component::ColliderComponent>();
        			cc -> setOffset(glm::vec2{0,0});

        			//添加PhysicsComponent，默认不受重力影响
        			game_object -> addComponent<component::PhysicsComponent>(&scene.getContext().getPhysicsEngine(),false);

        			//获取重力信息并设置
        			if (auto gravity = getTileProperty<bool>(object,"gravity");gravity) {
        				auto pc = game_object -> getComponent<component::PhysicsComponent>();
        				if (pc) {
        					pc -> setUseGravity(gravity.value());
        				}else {
        					spdlog::warn("对象：{}在设置重力信息时没有物理组件，请检查地图设置。",object_name);
        					game_object -> addComponent<component::PhysicsComponent>(&scene.getContext().getPhysicsEngine(),gravity.value());
        				}
        			}

        			//添加AnimationComponent
        			auto* ac = game_object -> addComponent<component::AnimationComponent>(&scene.getContext());
        			for (const auto& tile : tileset["tiles"]) {//按顺序遍历每一张图片
        				//如果图片含有animation对象，说明其为动画开头，创建动画，遍历animation获得动画的图片id和持续时间和当前动画的名字和是否循环
        				if (tile.contains("animation")) {
        					//获取当前动画的名字
        					auto anim_name = getTileProperty<std::string>(tile,"animationName");
        					auto isLoop = getTileProperty<bool>(tile,"loop");
        					//创建一个多图片的Animation对象
        					auto animation = std::make_unique<render::Animation>(anim_name.value(),isLoop.value(),true);

        					for (const auto& frame : tile["animation"]) {//获取每一帧的id和持续时间
        						//获取duration
        						auto duration_ms = frame.value("duration",0.0f);
        						auto duration = duration_ms / 1000.0f;

        						//获取图片id
        						auto id = frame.value("tileid",0);
        						//再遍历tiles，找到对应id的图片路径、图片尺寸和图片碰撞盒，找到后载入Animation对象
        						for (const auto& tile2 : tileset["tiles"]) {
        							if (tile2["id"] == id) {
        								auto w = tile2.value("imagewidth",0.0f);
        								auto h = tile2.value("imageheight",0.0f);
        								auto texture_id = resolvePath(tile2["image"].get<std::string>(),file_path);
        								SDL_FRect collider_rect;
        								if (getColliderRect(tile2)) {//如果不包含自定义碰撞盒，使用图片尺寸最为碰撞盒
        									collider_rect = getColliderRect(tile2).value();
        								}else {
        									collider_rect= SDL_FRect(0.0f,0.0f,w,h);
        								}
        								animation->addFrame({0,0,w,h},duration,texture_id,collider_rect);
        								break;
        							}
        						}
        					}
        					//将 Animation对象添加到 AnimationComponent中
        					ac -> addAnimation(std::move(animation));
        				}
        			}
        			//添加到场景
        			scene.addGameObject(std::move(game_object));
        		}

        	}
        	//图块集不属于动画类
        	else{
        		auto tile_info = getTileInByGid(gid,is_flip);
        		if (tile_info.sprite.getSourceID().empty()) {
        			spdlog::error("gid为{}的瓦片没有图像纹理",gid);
        			continue;
        		}

        		auto pos = glm::vec2(object.value("x",0.0f),object.value("y",0.0f));
				auto dst_size = glm::vec2(object.value("width",0.0f),object.value("height",0.0f));
        		pos = glm::vec2(pos.x, pos.y - dst_size.y);
				auto rotation = object.value("rotation",0.0f);

				auto src_size_opt = tile_info.sprite.getSrcRect();
				if (!src_size_opt) {
					spdlog::error("gid为：{}没有源矩形",gid);
					continue;
				}
				auto src_size = glm::vec2(src_size_opt -> w,src_size_opt -> h);
				auto scale = dst_size / src_size;

				const std::string& object_name = object.value("name","");

				auto game_object = std::make_unique<object::GameObject>(object_name);
				game_object -> addComponent<component::TransfromComponent>(&scene.getContext(),pos,scale,rotation);
				game_object -> addComponent<component::SpriteComponent>(&scene.getContext(),std::move(tile_info.sprite),utils::Alignment::NONE,scroll_factor,alpha);

				//获取瓦片json信息
				auto tile_json = getTileJsonByGid(gid);

				//获取碰信息：如果是对象有solid属性，表示地图平台
        		if (auto is_solid = getTileProperty<bool>(object,"solid"); is_solid) {
        			//判断是否有碰撞盒，没有则用图片作为碰撞盒
        			if (auto rect = getColliderRect(tile_json);rect) {
        				auto collider = std::make_unique<engine::physics::AABBCollider>(glm::vec2{rect -> w,rect ->h});
        				game_object -> addComponent<component::ColliderComponent>(std::move(collider));
        				auto* cc = game_object -> getComponent<component::ColliderComponent>();
        				cc -> setOffset(glm::vec2{rect -> x,rect -> y});
        			}else {
        				auto collider = std::make_unique<engine::physics::AABBCollider>(src_size);
        				game_object -> addComponent<engine::component::ColliderComponent>(std::move(collider));
        			}

        			//物理组件不受重力影响
        			game_object -> addComponent<engine::component::PhysicsComponent>(&scene.getContext().getPhysicsEngine(),false);

        			//设置标签方便物理引擎检索
        			game_object -> setTag("solid");
        		}
				else if (tile_info.type == component::TileType::SOLID) {
					auto collider = std::make_unique<engine::physics::AABBCollider>(src_size);
					game_object -> addComponent<engine::component::ColliderComponent>(std::move(collider));
					//物理组件不受重力影响
					game_object -> addComponent<engine::component::PhysicsComponent>(&scene.getContext().getPhysicsEngine(),false);
					//设置标签方便物理引擎检索
					game_object -> setTag("solid");
				}
				//如果非SOLID类型，检查自定义碰撞盒是否存在
				else if (auto rect = getColliderRect(tile_json);rect) {
					auto collider = std::make_unique<engine::physics::AABBCollider>(glm::vec2{rect -> w,rect ->h});
					game_object -> addComponent<component::ColliderComponent>(std::move(collider));
					auto* cc = game_object -> getComponent<component::ColliderComponent>();
					cc -> setOffset(glm::vec2{rect -> x,rect -> y});

					//物理组件，默认不受重力影响
					game_object -> addComponent<engine::component::PhysicsComponent>(&scene.getContext().getPhysicsEngine(),false);
				}

				//获取标签信息
				auto tag = getTileProperty<std::string>(tile_json,"tag");
				if (tag) {
					game_object -> setTag(tag.value());
				}
        		//如果是危险瓦片，且没有手动设置标签，则自动设置为“hazard
        		else if (tile_info.type == component::TileType::HAZARD) {
					game_object -> setTag("hazard");
				}

				//获取重力信息并设置
				auto gravity = getTileProperty<bool>(tile_json,"gravity");
				if (gravity) {
					auto pc = game_object -> getComponent<component::PhysicsComponent>();
					if (pc) {
						pc -> setUseGravity(gravity.value());
					}else {
						spdlog::warn("对象：{}在设置重力信息时没有物理组件，请检查地图设置。",object_name);
						game_object -> addComponent<component::PhysicsComponent>(&scene.getContext().getPhysicsEngine(),gravity.value());
					}
				}

        		//获取动画信息并设置
        		auto anim_string = getTileProperty<std::string>(tile_json,"animation");
        		if (anim_string) {
        			//解析string为JSON对象
        			nlohmann::json anim_json;
        			try {
        				anim_json = nlohmann::json::parse(anim_string.value());
        			}catch (const nlohmann::json::parse_error& e) {
        				spdlog::error("解析动画JSON字符串失败：{}",e.what());
        				continue;
        			}
        			//添加AnimationComponent
        			auto* ac = game_object -> addComponent<component::AnimationComponent>(&scene.getContext());
        			//添加动画到AnimationComponent
        			addAnimation(anim_json,ac,src_size);
        		}

        		//获取音效信息并设置
        		auto sound_string = getTileProperty<std::string>(tile_json,"sound");
				if (sound_string) {
					//解析string为json对象
					nlohmann::json sound_json;
					try {
						sound_json = nlohmann::json::parse(sound_string.value());
					}catch (const nlohmann::json::parse_error& e) {
						spdlog::error("解析音效json字符串失败",e.what());
						continue;
					}
					//添加AuidoComponent组件
					auto* audio_component = game_object -> addComponent<engine::component::AudioComponent>(&scene.getContext().getAudioPlayer(),&scene.getContext().getCamera());
					//添加音效到AudioComponent
					addSound(sound_json,audio_component);
				}

        		//获取生命信息并设置
        		auto health = getTileProperty<int>(tile_json,"health");
        		if (health) {
        			game_object -> addComponent<engine::component::HealthComponent>(&scene.getContext(),health.value());
        		}

	            //添加到场景
	            scene.addGameObject(std::move(game_object));
        	}
        }
    }
}

void engine::scene::LevelLoader::addAnimation(const nlohmann::json &anim_json, component::AnimationComponent *ac,
	const glm::vec2 &sprite_size) {
	//检查 anim_json必须是一个对象，并且ac不能为null
	if (!anim_json.is_object() || !ac) {
		spdlog::error("无效的动画JSON 或AnimationComponent指针");
		return;
	}
	//遍历动画JSON对象中的每个键值对
	for (const auto& anim : anim_json.items()) {
		const std::string& anim_name = anim.key();
		const auto& anim_info = anim.value();
		if (!anim_info.is_object()) {
			spdlog::warn("动画：{}的信息无效或为空",anim_name);
			continue;
		}
		//获取可能存在的动画帧信息
		auto duration_ms = anim_info.value("duration",100);
		auto duration = static_cast<float>(duration_ms) / 1000.0f;	//转为秒
		auto row = anim_info.value("row",0);
		//帧信息（数组）
		if (!anim_info.contains("frames") || !anim_info["frames"].is_array()) {
			spdlog::warn("动画：{}缺少 frames 数组",anim_name);
			continue;
		}
		//创建一个Animation对象
		auto animation = std::make_unique<render::Animation>(anim_name);

		//遍历数组并添加帧信息到animation对象
		for (const auto& frame : anim_info["frames"]) {
			if (!frame.is_number_integer()) {
				spdlog::warn("动画：{}中frames数组格式错误",anim_name);
				continue;
			}
			auto column = frame.get<int>();
			//计算源矩形
			SDL_FRect src_rect = {
				column*sprite_size.x,
				row*sprite_size.y,
				sprite_size.x,
				sprite_size.y
			};
			//添加动画帧到 Animation
			animation -> addFrame(src_rect,duration);
		}
		//将 Animation对象添加到 AnimationComponent中
		ac -> addAnimation(std::move(animation));

	}
}

void engine::scene::LevelLoader::addSound(const nlohmann::json &sound_json, component::AudioComponent* ac) {
	//检查 sound_json必须是一个对象，并且ac不能为null
	if (!sound_json.is_object() || !ac) {
		spdlog::error("无效的音效JSON 或AudioComponent指针");
		return;
	}
	for (const auto& sound : sound_json.items()) {
		const std::string& sound_name = sound.key();
		const std::string& sound_path = sound.value();
		if (sound_name.empty() || sound_path.empty()) {
			spdlog::warn("音效：{}缺少必要信息",sound_name);
			continue;
		}
		//添加音效
		ac -> addSound(sound_path,sound_name);
	}
}

std::optional<SDL_FRect> engine::scene::LevelLoader::getColliderRect(const nlohmann::json &tile_json) {
    if (!tile_json.contains("objectgroup")) return std::nullopt;
    auto& objectgroup = tile_json["objectgroup"];
    if (!objectgroup.contains("objects")) return std::nullopt;
    auto& objects = objectgroup["objects"];
    for (const auto & object: objects) {
        SDL_FRect rect = {
            object.value("x",0.0f),
            object.value("y",0.0f),
            object.value("width",0.0f),
            object.value("height",0.0f),
        };
        if (rect.w > 0 && rect.h > 0) return rect;
    }
    return std::nullopt;
}

std::optional<nlohmann::json> engine::scene::LevelLoader::getTileJsonByGid(int gid) const {
    //1.查找tileset_data_中小于等于gid的最近元素
    auto tileset_it = tileset_data_.upper_bound(gid);
    if (tileset_it == tileset_data_.begin()) {
        spdlog::error("gid为{}的瓦片未找到图块集",gid);
        return std::nullopt;
    }
    --tileset_it;
    //2.获取图块集json对象
    const auto& tileset = tileset_it->second;
    auto local_id = gid - tileset_it->first;    //计算瓦片在图块集中的局部id
    if (!tileset.contains("tiles")) {
        spdlog::error("Tileset文件：{}缺少tiles属性",tileset_it-> first);
        return std::nullopt;
    }
    //遍历tiles数组，根据id找到对应的瓦片并返回瓦片json
    const auto& tiles_json = tileset["tiles"];
    for (const auto& tile_json: tiles_json) {
        auto tile_id = tile_json.value("id",0);
        if (tile_id == local_id) {
            return {tile_json};
        }
    }
    return std::nullopt;
}

engine::component::TileType engine::scene::LevelLoader::getTileType(const nlohmann::json &tile_json) {
    if (tile_json.contains("properties")) {
        auto& properties = tile_json["properties"];
        for (auto& property : properties) {
            if (property.contains("name") && property["name"] == "solid") {
                auto is_solid = property.value("value",false);
                return is_solid ? component::TileType::SOLID : component::TileType::NORMAL;
            }
            else if (property.contains("name") && property["name"] == "slope") {
                auto slop_type = property.value("value","");
                if (slop_type == "0_1") {
                    return component::TileType::SLOPE_0_1;
                }else if (slop_type == "1_0") {
                    return component::TileType::SLOPE_1_0;
                }else if (slop_type == "0_2") {
                    return component::TileType::SLOPE_0_2;
                }else if (slop_type == "2_0") {
                    return component::TileType::SLOPE_2_0;
                }else if (slop_type == "2_1") {
                    return component::TileType::SLOPE_2_1;
                }else if (slop_type == "1_2") {
                    return component::TileType::SLOPE_1_2;
                }else {
                    spdlog::error("未知斜坡类型：{}",slop_type);
                    return component::TileType::NORMAL;
                }
            }
            else if (property.contains("name") && property["name"] == "unisolid") {
                auto is_unisolid = property.value("value",false);
                return is_unisolid ? component::TileType::UNISOLID : component::TileType::NORMAL;
            }
        	else if (property.contains("name") && property["name"] == "hazard") {
        		auto is_hazard = property.value("value",false);
        		return  is_hazard ? component::TileType::HAZARD : component::TileType::NORMAL;
        	}
        	else if (property.contains("name") && property["name"] == "ladder") {
        		auto is_ladder = property.value("value",false);
        		return is_ladder ? component::TileType::LADDER : component::TileType::NORMAL;
        	}
            //可添加更多属性
            // TODO
        }
    }
    return component::TileType::NORMAL;
}

engine::component::TileType engine::scene::LevelLoader::getTileTypeById(const nlohmann::json &tileset_json,
    int local_id) {
    if (tileset_json.contains("tiles")) {
        auto& tiles = tileset_json["tiles"];
        for (auto& tile : tiles) {
            if (tile.contains("id") && tile["id"] == local_id) {
                return getTileType(tile);
            }
        }
    }
    return component::TileType::NORMAL;
}

engine::component::TileInfo engine::scene::LevelLoader::getTileInByGid(int gid,bool is_flip) {
    if (gid == 0) {
        return {};
    }

    //upper_bound（x）查找第一个大于x的的键，返回迭代器
    auto tileset_it = tileset_data_.upper_bound(gid);
    if (tileset_it == tileset_data_.begin()) {
        spdlog::error("gid为：{}的瓦片未找到图块集",gid);
        return {};
    }
    --tileset_it;

    const auto& tileset = tileset_it -> second;
    auto local_id = gid - tileset_it->first;        //获取瓦片在图块集中的局部ID
    const std::string file_path = tileset.value("file_path","");
    if (file_path.empty()) {
        spdlog::error("fileset文件：{}缺少file_path属性",tileset_it -> first);
        return {};
    }

    if (tileset.contains("image")) {    //单一图片情况
        //获取图片路径
        auto texture_id = resolvePath(tileset["image"].get<std::string>(),file_path);
        //计算瓦片在网格中的坐标
        auto x = local_id % tileset["columns"].get<int>();
        auto y = local_id / tileset["columns"].get<int>();
        //根据坐标确定源矩形
        SDL_FRect texture_rect = {
            static_cast<float>(x*tile_size_.x),
            static_cast<float>(y*tile_size_.y),
            static_cast<float>(tile_size_.x),
            static_cast<float>(tile_size_.y)
        };
        render::Sprite sprite(texture_id,texture_rect,is_flip);
        auto tile_type = getTileTypeById(tileset,local_id);
        return {sprite,tile_type};
    }
	else { //多图片
        if (!tileset.contains("tiles")) {
            spdlog::error("tiles文件：{}缺少tiles属性",tileset_it -> first);
            return {};
        }
        //遍历tiles数组，根据id查找瓦片
        const auto& tiles_json = tileset["tiles"];
        for (const auto& tile_json: tiles_json) {
            auto tile_id = tile_json.value("id",0);
            if (tile_id == local_id) {//找到对应的瓦片，进行后续操作
                if (!tile_json.contains("image")) {//没有image字段，不符合数据要求，返回空信息
                    spdlog::error("tiles文件：{}中瓦片{}缺少image属性",tileset_it -> first,tile_id);
                    return {};
                }

                //接下来根据必要信息创建并返回TileInfo
                //获取图片路径
                auto texture_id = resolvePath(tile_json["image"].get<std::string>(),file_path);
                //先确认图片尺寸
                auto image_width = tile_json.value("imagewidth",0);
                auto image_height = tile_json.value("imageheight",0);
                SDL_FRect texture_rect = {
                    static_cast<float>(tile_json.value("x",0)),
                    static_cast<float>(tile_json.value("y",0)),
                    static_cast<float>(tile_json.value("width",image_width)),
                    static_cast<float>(tile_json.value("height",image_height))
                };
                render::Sprite sprite(texture_id,texture_rect,is_flip);
                auto tile_type = getTileType(tile_json);
                return {sprite,tile_type};
            }
        }
    }

    spdlog::error("图块集：{}中未找到gid为：{}的瓦片",tileset_it -> first,gid);
    return {};
}

void engine::scene::LevelLoader::loadTileset(const std::string &tileset_path, int first_gid) {
    std::ifstream tileset_file(tileset_path);
    if (! tileset_file.is_open()) {
        spdlog::error("无法打开 tileset文件：{}",tileset_path);
        return;
    }

    nlohmann::json ts_json;
    try {
        tileset_file >> ts_json;
    }catch (const nlohmann::json::exception& e) {
        spdlog::error("解析tileset json文件：{}失败：{}",tileset_path,e.what());
        return;
    }

    ts_json["file_path"] = tileset_path;
    tileset_data_[first_gid] = std::move(ts_json);
    spdlog::info("tileset文件：{}加载完成，firstgid：{}",tileset_path,first_gid);
}

std::string engine::scene::LevelLoader::resolvePath(const std::string& relative_path,const std::string& file_path) {
    try {
        //获取地图文件的父目录 “assets/maps/level1/tmj” -> "assets/maps"
        auto map_dir = std::filesystem::path(file_path).parent_path();

        //合并路径并返回
        auto final_path = std::filesystem::canonical(map_dir / relative_path);
        return final_path.string();

    }catch (const nlohmann::json::exception& e) {
        spdlog::error("解析路径失败：{}",e.what());
        return relative_path;
    }
}

bool engine::scene::LevelLoader::isAnimationObject(int gid) {
	if (gid == 0) {
		return false;
	}

	//upper_bound（x）查找第一个大于x的的键，返回迭代器
	auto tileset_it = tileset_data_.upper_bound(gid);
	if (tileset_it == tileset_data_.begin()) {
		spdlog::error("gid为：{}的瓦片未找到图块集",gid);
		return {};
	}
	--tileset_it;

	const auto& tileset = tileset_it -> second;
	if (tileset.contains("class") && tileset["class"].get<std::string>() == "animation") return true;
	return false;
}


