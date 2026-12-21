//
// Created by 25738 on 2026/12/6.
//

#include "Title1Scene.h"

#include <spdlog/spdlog.h>

#include "../../engine/scene/LevelLoader.h"
#include "../../engine/ui/UIButton.h"
#include "../../engine/ui/UILabel.h"
#include "../../engine/core/Context.h"
#include "../../engine/core/GameState.h"
#include "../../engine/ui/UIManager.h"
#include "../../engine/audio/AudioPlayer.h"
#include "../../engine/object/GameObject.h"

game::scene::Title1Scene::Title1Scene(engine::scene::SceneManager &scene_manager,
                                      engine::core::Context &context)
		:Scene("title1Scene", scene_manager, context)
{
	spdlog::trace("title1Scene创建");
}

void game::scene::Title1Scene::init() {

	engine::scene::LevelLoader level_loader;
	if (!level_loader.levelLoader("../assets/maps/title1.tmj",*this)) {
		spdlog::error("加载title1失败");
		return;
	}
	createUI();

	Scene::init();
	spdlog::trace("title1Scene初始化完成");
}

void game::scene::Title1Scene::createUI() {
	context_.getGameState().setState(engine::core::State::Title);
	auto logical_size = context_.getGameState().getLogicalSize();

	if (!ui_manager_ ->init(logical_size)) {
		spdlog::error("初始化UIManager失败");
		return;
	}

	context_.getAudioPlayer().playMusic("../assets/audio/music/menu_.wav");

	float spacing = 50;

	auto start_game = std::make_unique<engine::ui::UILabel>(context_.getTextRenderer(),"START GAME","../assets/fonts/TrajanPro.ttf",32,engine::utils::FColor{1.0f,1.0f,1.0f,1.0f});
	start_game -> setPosition(glm::vec2{(logical_size.x - start_game->getSize().x)/2.0f ,logical_size.y / 2.0f});
	auto start_game_button = std::make_unique<engine::ui::UIButton>(context_,start_game ->getPosition(),start_game ->getSize(),[this](){this -> onStartGameClick();},"../assets/audio/sound/UI/ui_change_selection.wav","../assets/audio/sound/UI/ui_button_confirm.wav");
	ui_manager_ -> addElement(std::move(start_game));
	ui_manager_ -> addElement(std::move(start_game_button));

	auto audio = std::make_unique<engine::ui::UILabel>(context_.getTextRenderer(),"AUDIO","../assets/fonts/TrajanPro.ttf",32,engine::utils::FColor{1.0f,1.0f,1.0f,1.0f});
	audio -> setPosition(glm::vec2{(logical_size.x - audio->getSize().x)/2.0f ,logical_size.y / 2.0f + spacing});
	auto audio_button = std::make_unique<engine::ui::UIButton>(context_,audio ->getPosition(),audio ->getSize(),[this](){this -> onAudioClick();},"../assets/audio/sound/UI/ui_change_selection.wav","../assets/audio/sound/UI/ui_button_confirm.wav");
	ui_manager_ -> addElement(std::move(audio));
	ui_manager_ -> addElement(std::move(audio_button));

	auto key_board = std::make_unique<engine::ui::UILabel>(context_.getTextRenderer(),"KEYBOARD","../assets/fonts/TrajanPro.ttf",32,engine::utils::FColor{1.0f,1.0f,1.0f,1.0f});
	key_board -> setPosition(glm::vec2{(logical_size.x - key_board->getSize().x)/2.0f ,logical_size.y / 2.0f + spacing*2});
	auto key_board_button = std::make_unique<engine::ui::UIButton>(context_,key_board ->getPosition(),key_board ->getSize(),[this](){this -> onKeyboardClick();},"../assets/audio/sound/UI/ui_change_selection.wav","../assets/audio/sound/UI/ui_button_confirm.wav");
	ui_manager_ -> addElement(std::move(key_board));
	ui_manager_ -> addElement(std::move(key_board_button));

	auto change_theme = std::make_unique<engine::ui::UILabel>(context_.getTextRenderer(),"CHANGE THEME","../assets/fonts/TrajanPro.ttf",32,engine::utils::FColor{1.0f,1.0f,1.0f,1.0f});
	change_theme -> setPosition(glm::vec2{(logical_size.x - change_theme->getSize().x)/2.0f ,logical_size.y / 2.0f + spacing*3});
	auto change_theme_button = std::make_unique<engine::ui::UIButton>(context_,change_theme ->getPosition(),change_theme ->getSize(),[this](){this -> onChangeThemeClick();},"../assets/audio/sound/UI/ui_change_selection.wav","../assets/audio/sound/UI/ui_button_confirm.wav");
	ui_manager_ -> addElement(std::move(change_theme));
	ui_manager_ -> addElement(std::move(change_theme_button));

	auto quit_game = std::make_unique<engine::ui::UILabel>(context_.getTextRenderer(),"QUIT GAME","../assets/fonts/TrajanPro.ttf",32,engine::utils::FColor{1.0f,1.0f,1.0f,1.0f});
	quit_game -> setPosition(glm::vec2{(logical_size.x - quit_game->getSize().x)/2.0f ,logical_size.y / 2.0f + spacing*4});
	auto quit_game_button = std::make_unique<engine::ui::UIButton>(context_,quit_game ->getPosition(),quit_game ->getSize(),[this](){this -> onQuitGameClick();},"../assets/audio/sound/UI/ui_change_selection.wav","../assets/audio/sound/UI/ui_button_confirm.wav");
	ui_manager_ -> addElement(std::move(quit_game));
	ui_manager_ -> addElement(std::move(quit_game_button));
}

void game::scene::Title1Scene::onStartGameClick() {
	spdlog::error("按下开始按钮");
	findGameObjectByName("left1")->getComponent<engine::component::AnimationComponent>()->playAnimation("left");
	findGameObjectByName("right1")->getComponent<engine::component::AnimationComponent>()->playAnimation("right");
}

void game::scene::Title1Scene::onAudioClick() {
	spdlog::error("按下Audio按钮");
	findGameObjectByName("left2")->getComponent<engine::component::AnimationComponent>()->playAnimation("left");
	findGameObjectByName("right2")->getComponent<engine::component::AnimationComponent>()->playAnimation("right");
}

void game::scene::Title1Scene::onKeyboardClick() {
	spdlog::error("按下Keyboard按钮");
	findGameObjectByName("left3")->getComponent<engine::component::AnimationComponent>()->playAnimation("left");
	findGameObjectByName("right3")->getComponent<engine::component::AnimationComponent>()->playAnimation("right");
}

void game::scene::Title1Scene::onChangeThemeClick() {
	spdlog::error("按下ChangeTheme按钮");
	findGameObjectByName("left4")->getComponent<engine::component::AnimationComponent>()->playAnimation("left");
	findGameObjectByName("right4")->getComponent<engine::component::AnimationComponent>()->playAnimation("right");
}

void game::scene::Title1Scene::onQuitGameClick() {
	spdlog::error("按下QuitGame按钮");
	findGameObjectByName("left5")->getComponent<engine::component::AnimationComponent>()->playAnimation("left");
	findGameObjectByName("right5")->getComponent<engine::component::AnimationComponent>()->playAnimation("right");
}
