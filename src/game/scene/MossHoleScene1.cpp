//
// Created by 25738 on 2026/12/25.
//

#include "MossHoleScene1.h"
#include "../../engine/scene/LevelLoader.h"
#include "../../engine/object/GameObject.h"
#include <spdlog/spdlog.h>

game::scene::MossHoleScene1::MossHoleScene1(engine::scene::SceneManager &scene_manager, engine::core::Context &context)
:Scene("title2Scene",scene_manager, context)
{
	spdlog::trace("MossHoleScene1创建");
}

void game::scene::MossHoleScene1::init() {
	engine::scene::LevelLoader level_loader;
	if (!level_loader.levelLoader("../assets/maps/MossHole/scene1.tmj",*this)) {
		spdlog::error("加载MossHoleScene1失败");
		return;
	}
	findGameObjectByName("player2")->getComponent<engine::component::AnimationComponent>()->playAnimation("Attack_0");
	findGameObjectByName("plant1")->getComponent<engine::component::AnimationComponent>()->playAnimation("grass_0");
	findGameObjectByName("plant2")->getComponent<engine::component::AnimationComponent>()->playAnimation("grass_3");

	Scene::init();
	spdlog::trace("MossHoleScene1初始化完成");
}
