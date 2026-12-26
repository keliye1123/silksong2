//
// Created by 25738 on 2026/12/5.
//

#ifndef SUNNYLAND_MATH_H
#define SUNNYLAND_MATH_H
#include <glm/vec2.hpp>

#define DEBUG_MODE

//创建中转数据类型，在引擎层中使用SDL3的库，中转为自己的数据类型
//在游戏层中使用自己的数据类型，不会依赖SDL3

namespace engine::utils {

	struct Rect {
		glm::vec2 position;
		glm::vec2 size;
	};

	struct FColor {
		float r;
		float g;
		float b;
		float a;
	};
}

#endif //SUNNYLAND_MATH_H
