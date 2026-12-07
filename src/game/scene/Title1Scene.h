//
// Created by 25738 on 2026/12/6.
//

#ifndef HK_GAME2_TITLE1SCENE_H
#define HK_GAME2_TITLE1SCENE_H

#include "../../engine/scene/Scene.h"

namespace game::scene {

	class Title1Scene final: public engine::scene::Scene{

	public:
		Title1Scene(engine::scene::SceneManager& scene_manager, engine::core::Context& context);
		~Title1Scene()override = default;

		Title1Scene(const Title1Scene&) = delete;
		Title1Scene& operator=(const Title1Scene&) = delete;
		Title1Scene(Title1Scene&&) = delete;
		Title1Scene& operator=(Title1Scene&&) = delete;

		void init() override;

	private:
		void createUI();
		// 按钮回调函数
		void onStartGameClick();
		void onAudioClick();
		void onKeyboardClick();
		void onChangeThemeClick();
		void onQuitGameClick();
	};

}




#endif //HK_GAME2_TITLE1SCENE_H
