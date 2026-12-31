//
// Created by 25738 on 2026/12/31.
//

#ifndef HK_GAME2_MOSSHOLESCENE2_H
#define HK_GAME2_MOSSHOLESCENE2_H

#include "../../engine/scene/Scene.h"


namespace game::scene {

	class MossHoleScene2 final : public engine::scene::Scene{

	private:
		engine::object::GameObject* player_ = nullptr;

	public:
		MossHoleScene2(engine::scene::SceneManager& scene_manager, engine::core::Context& context);
		~MossHoleScene2() override = default;

		MossHoleScene2(const MossHoleScene2&) = delete;
		MossHoleScene2(MossHoleScene2&&) = delete;
		MossHoleScene2& operator=(const MossHoleScene2&) = delete;
		MossHoleScene2& operator=(MossHoleScene2&&) = delete;

		void init() override;
		void handleInput() override;

	private:
		bool initLevel();
		bool initPlayer();

	};

}

#endif //HK_GAME2_MOSSHOLESCENE2_H
