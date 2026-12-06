//
// Created by 25738 on 2026/10/28.
//

#include "InputManager.h"

#include <SDL3/SDL_mouse.h>
#include <SDL3/SDL_render.h>

#include "../core/Config.h"
#include <spdlog/spdlog.h>

namespace engine::input {
    InputManager::InputManager(SDL_Renderer *renderer,const core::Config *config) {
        if (!config) {
            throw std::runtime_error("InputManager加载配置键盘错误，config指针为空");
        }
        if (!renderer) {
            throw std::runtime_error("InputManager加载配置键盘错误，renderer指针为空");
        }
        renderer_ = renderer;
        initMapping(config);
        SDL_GetMouseState(&mouse_pos_.x,&mouse_pos_.y);
        spdlog::trace("初始化鼠标位置{},{}", mouse_pos_.x,mouse_pos_.y);
    }

    void InputManager::update() {
        //根据上一帧更新动作
        for (auto& it : action_to_states_) {
            if (it.second == ActionStates::PRESSED) {
                it.second = ActionStates::HOVERING;
            }else if (it.second == ActionStates::RELEASED) {
                it.second = ActionStates::NORMAL;
            }
        }

        //处理所有待处理事件
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            processEvents(event);
        }
    }

    bool InputManager::isNormal(const std::string &action) {
        if (action_to_states_.find(action) == action_to_states_.end()) {
            spdlog::warn("尝试获取不存在action的状态：{}", action);
            return false;
        }
        if (action_to_states_[action] == ActionStates::NORMAL) {
            return true;
        }
        return false;
    }

    bool InputManager::isPressed(const std::string &action) {
        if (action_to_states_.find(action) == action_to_states_.end()) {
            spdlog::warn("尝试获取不存在action的状态：{}", action);
            return false;
        }
        if (action_to_states_[action] == ActionStates::PRESSED) {
            return true;
        }
        return false;
    }

    bool InputManager::isHovering(const std::string &action) {
        if (action_to_states_.find(action) == action_to_states_.end()) {
            spdlog::warn("尝试获取不存在action的状态：{}", action);
            return false;
        }
        if (action_to_states_[action] == ActionStates::HOVERING) {
            return true;
        }
        return false;
    }

    bool InputManager::isReleased(const std::string &action) {
        if (action_to_states_.find(action) == action_to_states_.end()) {
            spdlog::warn("尝试获取不存在action的状态：{}", action);
            return false;
        }
        if (action_to_states_[action] == ActionStates::RELEASED) {
            return true;
        }
        return false;
    }

    bool InputManager::shouldQuit() const {
        return should_quit_;
    }

    glm::vec2 InputManager::getMousePos() const {
        float x;
        float y;
        SDL_RenderCoordinatesFromWindow(renderer_,mouse_pos_.x,mouse_pos_.y,&x,&y);
        return {x,y};    }

    void InputManager::processEvents(const ::SDL_Event &event) {
        switch (event.type) {
            case SDL_EVENT_KEY_DOWN:
            case SDL_EVENT_KEY_UP: {
                SDL_Scancode scancode = event.key.scancode;
                // 获取按键的scancode
                bool is_down = event.key.down;
                bool is_repeat = event.key.repeat;
                auto it = input_to_action_map_.find(scancode);
                if (it != input_to_action_map_.end()) {
                    // 如果按键有对应的action
                    const std::vector<std::string>& associated_actions = it->second;
                    for (const std::string& action_name : associated_actions) {
                        updateActionStates(action_name, is_down, is_repeat); // 更新action状态
                    }
                }
                break;
            }
            case SDL_EVENT_MOUSE_BUTTON_DOWN:
            case SDL_EVENT_MOUSE_BUTTON_UP: {
                Uint32 button = event.button.button; //获取鼠标按钮
                bool is_down = event.button.down;
                auto it = input_to_action_map_.find(button);
                if (it != input_to_action_map_.end()) {
                    //如果鼠标按钮有对应的action

                    const std::vector<std::string>& associated_actions = it->second;
                    for (const std::string& action_name : associated_actions) {
                        //鼠标事件不考虑repeat，所以第三个参数传false
                        updateActionStates(action_name, is_down, false); // 更新action状态
                    }
                }
                //在点击时更新鼠标位置
                mouse_pos_ = {event.button.x, event.button.y};
                break;
            }
            case SDL_EVENT_MOUSE_MOTION:
                mouse_pos_ = {event.button.x, event.button.y};
                break;
            case SDL_EVENT_QUIT:
                should_quit_ = true;
            default:
                break;
        }
    }

    void InputManager::initMapping(const core::Config *config) {
        spdlog::trace("初始化映射");
        actions_to_key_map_ = config -> input_mapping_;
        input_to_action_map_.clear();
        input_to_action_map_.clear();
        action_to_states_.clear();

        //如果配置中没有定义鼠标按钮动作(通常不需要配置)，则添加默认映射，用于UI
        if (actions_to_key_map_.find("MouseLeftClick") == actions_to_key_map_.end()) {
            spdlog::debug("配置中没有定义 'MouseLeftClick'动作,添加默认映射到 'MouseLeft'");
            actions_to_key_map_["MouseLeftClick"] = {"MouseLeft"};
        }
        //如果缺失则添加默认映射
        if (actions_to_key_map_.find("MouseRightClick") == actions_to_key_map_.end()) {
            spdlog::debug("配置中没有定义'MouseRightClick'动作,添加默认映射到 'MouseRight'");
            actions_to_key_map_["MouseRightClick"] = {"MouseRight"};// 如果缺失则添加默认映射
        }

        for (auto& it : actions_to_key_map_) {
            action_to_states_[it.first] = ActionStates::NORMAL;

            for (auto key_name : it.second) {
                SDL_Scancode scancode = scancodeFromString(key_name);
                Uint32 mouse_button = mouseButtonUint32FromString(key_name);

                if (scancode != SDL_SCANCODE_UNKNOWN) {
                    input_to_action_map_[scancode].push_back(it.first);
                    spdlog::trace("映射scancode:{}到动作{}",key_name,it.first);
                }else if (mouse_button != 0) {
                    input_to_action_map_[mouse_button].push_back(it.first);
                    spdlog::trace("映射mouse:{}到动作{}",key_name,it.first);
                }else {
                    spdlog::warn("输入映射警告：未知键{}用于动作{}",key_name,it.first);
                }

            }

        }
        spdlog::trace("按键映射初始化成功");
    }

    void InputManager::updateActionStates(const std::string &action_name, bool is_input_active, bool is_repeat) {
        auto it = action_to_states_.find(action_name);
        if (it == action_to_states_.end()) {
            spdlog::warn("尝试更新未注册的动作状态：{}",action_name);
            return;
        }
        if (is_input_active) {
            // 输入被激活（按下)
            if (is_repeat) {
                it->second = ActionStates::HOVERING;
            } else {
                // 非重复的按下事件
                it->second = ActionStates::PRESSED;
            }
        }else { //输入被释放(松开）
            it->second = ActionStates::RELEASED;
        }

    }

    SDL_Scancode InputManager::scancodeFromString(const std::string &key) {
        return SDL_GetScancodeFromName(key.c_str());
    }

    Uint32 InputManager::mouseButtonUint32FromString(const std::string &button_name) {
        if (button_name == "MouseLeft") return SDL_BUTTON_LEFT;
        if (button_name ==
        "MouseMiddle") return SDL_BUTTON_MIDDLE;
        if (button_name == "MouseRight") return SDL_BUTTON_RIGHT;
        // SDL 还定义了 SDL_BUTTON_X1 和 SDL_BUTTON_X2
        if (button_name == "MouseX1") return SDL_BUTTON_X1;
        if (button_name == "MouseX2") return SDL_BUTTON_X2;
        return 0;
    }
}
