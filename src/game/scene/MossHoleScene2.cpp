//
// Created by 25738 on 2026/12/31.
//

#include "MossHoleScene2.h"
#include "../../engine/scene/LevelLoader.h"
#include "../../engine/object/GameObject.h"
#include "../../engine/core/Context.h"
#include "../../engine/render/Camera.h"
#include "../../engine/input/InputManager.h"
#include "../../engine/scene/SceneManager.h"
#include "../component/PlayerComponent.h"
#include "../component/state/PlayerState.h"
#include "../../engine/core/GameState.h"

game::scene::MossHoleScene2::
MossHoleScene2(engine::scene::SceneManager &scene_manager, engine::core::Context &context)
:Scene("MossHoleScene2",scene_manager, context)
{
	spdlog::trace("MossHoleScene2创建");

}

void game::scene::MossHoleScene2::init() {
	if (is_initialized_) {
		spdlog::error("MossHoleScene2已经初始化过了，重复调用init()。");
		return;
	}
	spdlog::trace("MossHoleScene2初始化开始");
	context_.getGameState().setState(engine::core::State::Playing);

	if (!initLevel()) {
		spdlog::error("关卡初始化失败");
		context_.getInputManager().setShouldQuit(true);
		return;
	}
	if (!initPlayer()) {
		spdlog::error("玩家初始化失败");
		context_.getInputManager().setShouldQuit(true);
		return;
	}

	findGameObjectByName("player")->getComponent<engine::component::AnimationComponent>()->playAnimation("Idle");

	Scene::init();
	spdlog::trace("MossHoleScene2初始化完成");
}

void game::scene::MossHoleScene2::handleInput() {
	Scene::handleInput();
}

bool game::scene::MossHoleScene2::initLevel() {
	//加载关卡
	engine::scene::LevelLoader level_loader;
	if (!level_loader.levelLoader("../assets/maps/MossHole/scene2.tmj",*this)) {
		spdlog::error("加载MossHoleScene2失败");
		return false;
	}

	//设置相机边界
	auto world_size = glm::vec2(160*32,50*36);
	context_.getCamera().setBoundaryPosition(glm::vec2{context_.getCamera().getSize().x - world_size.x,context_.getCamera().getSize().y - world_size.y});
	context_.getCamera().setBoundarySize(world_size);
	context_.getCamera().setPosition(glm::vec2(0.0f,0.0f));//开始时重置相机位置，以免切换晃动
	//设置世界边界
	context_.getPhysicsEngine().setWorldBounds({context_.getCamera().getSize().x - world_size.x,context_.getCamera().getSize().y - world_size.y,world_size.x,world_size.y});


	spdlog::trace("关卡初始化成功");
	return true;
}

bool game::scene::MossHoleScene2::initPlayer() {
	player_ = findGameObjectByName("player");
	if (!player_) {
		spdlog::error("未找到玩家对象");
		return false;
	}

	//添加PlayerComponent到玩家
	auto player_component = player_-> addComponent<component::PlayerComponent>(&this -> getContext());
	if (!player_component) {
		spdlog::error("无法添加PlayerComponent到玩家对象");
		return false;
	}

	//相机跟随玩家
	auto* player_transform = player_ -> getComponent<engine::component::TransfromComponent>();
	if (!player_transform) {
		spdlog::error("玩家对象没有 Transform组件，无法设置相机目标");
	}
	context_.getCamera().setTarget(player_transform);

	spdlog::trace("Player初始化完成");
	return true;
}
