

#ifndef SUNNYLAND_LEVELLOADER_H
#define SUNNYLAND_LEVELLOADER_H
#include <string>
#include <glm/vec2.hpp>
#include <nlohmann/json.hpp>

#include "../component/ParallaxComponent.h"
#include "../component/TileLayerComponent.h"
#include "../component/AnimationComponent.h"
#include "../component/AudioComponent.h"

namespace engine::scene {

    class Scene;

    class LevelLoader final {

    private:
        std::string map_path_;      //地图路径
        glm::ivec2 map_size_;       //地图尺寸（瓦片数量）
        glm::ivec2 tile_size_;      //瓦片尺寸（像素）
        std::map<int,nlohmann::json> tileset_data_;

    public:
        LevelLoader();
        ~LevelLoader();

        bool levelLoader(const std::string& map_path, Scene& scene);



    private:
        void loadImageLayer(const nlohmann::json& layer_json, Scene& scene);    //加载图片层
        void loadTileLayer(const nlohmann::json& layer_json, Scene& scene);     //加载瓦片曾
        void loadObjectLayer(const nlohmann::json& layer_json,Scene& scene);    //加载对象层

    	void addAnimation(const nlohmann::json& anim_json,component::AnimationComponent* ac,const glm::vec2& sprite_size);
		void addSound(const nlohmann::json& sound_json,component::AudioComponent* ac);

        //获取瓦片属性
        template<typename T>
        std::optional<T> getTileProperty(const nlohmann::json& tile_json, const std::string& property_name) {
            if (!tile_json.contains("properties")) return std::nullopt;
            const auto& properties = tile_json["properties"];
            for (const auto& property : properties) {
                if (property.contains("name") && property["name"] == property_name) {
                    if (property.contains("value")) {
                        return property["value"].get<T>();
                    }
                }
            }
            return std::nullopt;
        }

        //获取瓦片的碰撞器矩形
        std::optional<SDL_FRect> getColliderRect(const nlohmann::json& tile_json);

        //根据gid获取瓦片json

        [[nodiscard]] std::optional<nlohmann::json> getTileJsonByGid(int gid)const;

        component::TileType getTileType(const nlohmann::json& tile_json);
        component::TileType getTileTypeById(const nlohmann::json& tileset_json,int local_id);

        component::TileInfo getTileInByGid(int gid,bool is_flip);

        void loadTileset(const std::string& tileset_path,int first_gid);

        //解析地图路径，解析json文件中的地图路径
        std::string resolvePath(const std::string& relative_path,const std::string& file_path);

    	bool isAnimationObject(int gid);

    	//解析gid判断其是否左右翻转
    	//TODO
    	//后面可修改判断更多翻转类型
    	bool isFlip(int gid){return (gid & 0x80000000) != 0;}
    };
}




#endif //SUNNYLAND_LEVELLOADER_H
