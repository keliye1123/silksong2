//
// Created by 25738 on 2026/10/28.
//

#ifndef SUNNYLAND_INPUTMANAGER_H
#define SUNNYLAND_INPUTMANAGER_H

#include <map>
#include <string>
#include <unordered_map>
#include <variant>
#include <glm/vec2.hpp>
#include <SDL3/SDL_scancode.h>

namespace engine::core {
    class Config;
}

union SDL_Event;
struct SDL_Renderer;

namespace engine::input {

enum class ActionStates {
    NORMAL,
    PRESSED,
    HOVERING,
    RELEASED
};

    class InputManager final{

    private:
        std::unordered_map<std::string,std::vector<std::string>> actions_to_key_map_;
        std::unordered_map<std::variant<Uint32,SDL_Scancode> ,std::vector<std::string>> input_to_action_map_;
        std::unordered_map<std::string,ActionStates> action_to_states_;

        bool should_quit_ = false;
        glm::vec2 mouse_pos_{};

        SDL_Renderer *renderer_ = nullptr;

     public:
        InputManager(SDL_Renderer *renderer,const core::Config* config);

        InputManager(const InputManager&) = delete;
        InputManager(InputManager&&) = delete;
        InputManager& operator=(const InputManager&) = delete;
        InputManager& operator=(InputManager&&) = delete;

        void update();

        bool isNormal(const std::string& action);
        bool isPressed(const std::string& action);
        bool isHovering(const std::string& action);
        bool isReleased(const std::string& action);

        [[nodiscard]] bool shouldQuit() const;
        void setShouldQuit(bool value){should_quit_ = value;}

        [[nodiscard]] glm::vec2 getMousePos() const;

     private:
        void processEvents(const SDL_Event& event);
        void initMapping(const core::Config* config);
        void updateActionStates(const std::string& action,bool is_input_active,bool is_repeat);
        SDL_Scancode scancodeFromString(const std::string& key);
        Uint32 mouseButtonUint32FromString(const std::string& button_name);
    };

}




#endif //SUNNYLAND_INPUTMANAGER_H
