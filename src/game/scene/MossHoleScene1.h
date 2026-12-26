//
// Created by 25738 on 2026/12/25.
//

#ifndef HK_GAME2_MOSSHOLESCENE1_H
#define HK_GAME2_MOSSHOLESCENE1_H

#include "../../engine/scene/Scene.h"

namespace game::scene {

	class MossHoleScene1 final : public engine::scene::Scene{

	private:
		engine::object::GameObject* player_ = nullptr;

	public:
		MossHoleScene1(engine::scene::SceneManager& scene_manager, engine::core::Context& context);
		~MossHoleScene1() override = default;

		MossHoleScene1(const MossHoleScene1&) = delete;
		MossHoleScene1(MossHoleScene1&&) = delete;
		MossHoleScene1& operator=(const MossHoleScene1&) = delete;
		MossHoleScene1& operator=(MossHoleScene1&&) = delete;

		void init() override;
		void handleInput() override;

	private:
		bool initLevel();
		bool initPlayer();

	};

}




#endif //HK_GAME2_MOSSHOLESCENE1_H
