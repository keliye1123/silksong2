//
// Created by 25738 on 2026/12/6.
//

#ifndef HK_GAME2_TITLE2SCENE_H
#define HK_GAME2_TITLE2SCENE_H

#include "../../engine/scene/Scene.h"

namespace game::scene {

	class Title2Scene final:public engine::scene::Scene{

	public:
		Title2Scene(engine::scene::SceneManager& scene_manager, engine::core::Context& context);
		~Title2Scene() override = default;

		Title2Scene(const Title2Scene&) = delete;
		Title2Scene(Title2Scene&&) = delete;
		Title2Scene& operator=(const Title2Scene&) = delete;
		Title2Scene& operator=(Title2Scene&&) = delete;

		void init() override;

	private:
		void createUI();
		// 按钮回调函数
		void onStartGameClick();
		void offStartGameClick();
		void onAudioClick();
		void offAudioClick();
		void onKeyboardClick();
		void offKeyboardClick();
		void onChangeThemeClick();
		void offChangeThemeClick();
		void ChangeThemeClick();
		void onQuitGameClick();
		void offQuitGameClick();
		void QuitGameClick();
	};

}




#endif //HK_GAME2_TITLE2SCENE_H
