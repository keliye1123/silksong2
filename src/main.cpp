#include <spdlog/spdlog.h>

#include "engine/core/GameApp.h"
#include "game/scene/Title1Scene.h"
#include "game/scene/Title2Scene.h"

void setupInitialScene(engine::scene::SceneManager& scene_manager) {
	auto current_scene = std::make_unique<game::scene::Title2Scene>(scene_manager,scene_manager.getContext());
	scene_manager.requestPushScene(std::move(current_scene));
}


int main() {
	engine::core::GameApp app;
	app.registerSceneSetup(setupInitialScene);
	app.run();
	return 0;
}
