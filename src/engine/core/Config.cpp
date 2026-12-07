//
// Created by 25738 on 2026/10/28.
//

#include "Config.h"

#include <fstream>
#include <nlohmann/json.hpp>
#include <spdlog/spdlog.h>

namespace engine::core {

    Config::Config(const std::string &file_path) {
        loadFromFile(file_path);
    }

    bool Config::loadFromFile(const std::string &file_path) {
        std::ifstream file(file_path);
        if (!file.is_open()) {
            spdlog::warn("配置文件{}未找到，使用默认设置并创建",file_path);
            if (!saveToFile(file_path)) {
                spdlog::error("无法创建默认配置文件{}",file_path);
                return false;
            }
            return false;
        }

        try {
            nlohmann::json j;
            file >> j;
            fromJson(j);
            spdlog::trace("成功从{}加载配置文件",file_path);
            file.close();
            return true;
        }catch (std::exception &e) {
            spdlog::error("读取配置文件{}错误:{}",file_path,e.what());
        }
        return false;
    }

    bool Config::saveToFile(const std::string &file_path) {
        std::ofstream file(file_path);
        if (!file.is_open()) {
            spdlog::error("无法打开配置文件{}并进行写入",file_path);
            return false;
        }

        try {
            nlohmann::json j = toJson();
            file << j.dump(4);
            spdlog::trace("成功保存配置文件");
            return true;
        }catch (std::exception &e) {
            spdlog::error("写入配置文件{}错误：{}",file_path,e.what());
        }
        return false;
    }

    //把json文件中的值赋给游戏数据
    void Config::fromJson(const nlohmann::json &j) {
        if (j.contains("windows")) {
            const auto& config = j["windows"];
            windowTitle_ = config.value("title",windowTitle_);
            windows_width = config.value("width",windows_width);
            windows_height = config.value("height",windows_height);
            windows_resizable = config.value("resizable",windows_resizable);
        	window_logical_width = config.value("logical_width",window_logical_width);
        	window_logical_height = config.value("logical_height",window_logical_height);
        }

        if (j.contains("graphics")) {
            const auto& config = j["graphics"];
            vsync_enabled_ = config.value("vsync",vsync_enabled_);
        }
        if (j.contains("performance")) {
            const auto& config = j["performance"];
            target_fps_ = config.value("fps",target_fps_);
            if (target_fps_ < 0) {
                spdlog::warn("目标fps不能为负数，fps设置为0");
                target_fps_ = 0;
            }
        }
        if (j.contains("audio")) {
            const auto& config = j["audio"];
        	//保存音量配置
            // TODO
        }
        if (j.contains("input_mapping") && j["input_mapping"].is_object()) {
            const auto& config = j["input_mapping"];
            try {
                auto input_mapping = config.get<std::unordered_map<std::string,std::vector<std::string>>>();
                input_mapping_ = std::move(input_mapping);
                spdlog::trace("成功加载键位映射");
            }catch (std::exception &e) {
                spdlog::warn("配置加载警告，加载键位映射措施，使用默认映射: {}",e.what());
            }
        }else {
            spdlog::trace("配置未找到input_mapping，使用默认映射");
        }
    }

    //把游戏数据传到文件
    nlohmann::ordered_json Config::toJson() {
        return nlohmann::ordered_json{
            {"windows",{
                {"title",windowTitle_},
                {"width",windows_width},
                {"height",windows_height},
                {"resizable",windows_resizable}
            }},
            {"graphics",{
                {"vsync",vsync_enabled_}
            }},
            {"performance",{
                {"fps",target_fps_}
            }},
            {"audio",{
            }},
            {"input_mappings",input_mapping_}
        };
    }

}


