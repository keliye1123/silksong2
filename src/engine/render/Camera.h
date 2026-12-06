
#ifndef SUNNYLAND_CAMERA_H
#define SUNNYLAND_CAMERA_H

#include <optional>
#include <glm/glm.hpp>

namespace engine::component {
    class TransfromComponent;
}

namespace engine::render {

    class Render;

    class Camera final {
        friend Render;

    private:
        glm::vec2 position_ = glm::vec2(0.0f);
        glm::vec2 size_ = glm::vec2(0.0f);
        std::optional<glm::vec2> boundary_position_ = glm::vec2(0.0f);
        std::optional<glm::vec2> boundary_size_ = glm::vec2(0.0f);
        float smooth_speed_ = 5.0f;
        engine::component::TransfromComponent* target_ = nullptr;

    public:
        Camera(glm::vec2 position,glm::vec2 size,std::optional<glm::vec2> boundary_position = std::nullopt,std::optional<glm::vec2> boundary_size = std::nullopt);

        Camera(const Camera& camera) = delete;
        Camera& operator=(const Camera& camera) = delete;
        Camera(Camera&& camera) = delete;
        Camera& operator=(Camera&& camera) = delete;

        void update(float dt);
        void move(glm::vec2 offset);

        void setPosition(glm::vec2 position) {position_ = position;clampPosition();}
        [[nodiscard]] glm::vec2 getPosition() const{return position_;}
        void setSize(glm::vec2 size){size_ = size;}
        [[nodiscard]] glm::vec2 getSize() const{return size_;}
        void setBoundaryPosition(std::optional<glm::vec2>  boundary_position){boundary_position_ = boundary_position;clampPosition();}
        [[nodiscard]] std::optional<glm::vec2> getBoundaryPosition() const{return boundary_position_;}
        void setBoundarySize(std::optional<glm::vec2> boundary_size){boundary_size_ = boundary_size;}
        [[nodiscard]] std::optional<glm::vec2> getBoundarySize() const{return boundary_size_;}
        void setTarget(component::TransfromComponent* target);
        [[nodiscard]] component::TransfromComponent* getTarget() const;

    private:
        void clampPosition();
    };

}




#endif //SUNNYLAND_CAMERA_H
