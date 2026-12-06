//
// Created by 25738 on 2026/10/30.
//

#include "Context.h"

#include <spdlog/spdlog.h>

namespace engine::core {

     Context::Context(input::InputManager& inputManager, render::Render &render, render::Camera &camera,render::TextRenderer& text_renderer,
    resource::ResourceManager &resourceManager,physics::PhysicsEngine& physicsEngine,audio::AudioPlayer& audioPlayer,core::GameState& gameState)
:	inputManager_(inputManager),
	render_(render),
	camera_(camera),
	textRenderer_(text_renderer),
	resourceManager_(resourceManager),
	physicsEngine_(physicsEngine),
	audioPlayer_(audioPlayer),
	gameState_(gameState)
	{
        spdlog::trace("Context上下文创建");
    }
}


