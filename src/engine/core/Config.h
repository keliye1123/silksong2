//
// Created by 25738 on 2026/10/28.
//

#ifndef SUNNYLAND_CONFIG_H
#define SUNNYLAND_CONFIG_H

#include <nlohmann/json_fwd.hpp>
#include <string>
#include <unordered_map>

namespace engine::core {

    class Config final {

    public:
        //窗口设置
        std::string windowTitle_ = "SunnyLand";
        int windows_width = 1280;
        int windows_height = 720;
        int window_logical_width = 640;
        int window_logical_height = 360;
        bool windows_resizable = true;

        //图形设置
        bool vsync_enabled_ = true;     //是否启用垂直同步

        int target_fps_ = 120;

        std::unordered_map<std::string,std::vector<std::string>> input_mapping_ = {
            {"move_left",{"A","Left"}},
            {"move_right",{"D","Right"}},
            {"move_up",{"W","Up"}},
            {"move_down",{"S","Down"}},
            {"jump",{"J","Space"}},
            {"attack",{"k","MouseLeft"}},
            {"pause",{"P","Escape"}}
        };

        std::string file_path_;

    public:
        explicit Config(const std::string& file_path);

        Config(const Config& config) = delete;
        Config(Config&& config) = delete;
        Config& operator=(const Config& config) = delete;
        Config& operator=(Config&& config) = delete;

        bool loadFromFile(const std::string& file_path);
        bool saveToFile(const std::string& file_path);

    private:
        void fromJson(const nlohmann::json& j); //从Json对象反序列化配置
        nlohmann::ordered_json toJson();        //将当前配置转为JSON对象

    };

}




#endif //SUNNYLAND_CONFIG_H
