

#ifndef SUNNYLAND_COLLIDER_H
#define SUNNYLAND_COLLIDER_H
#include <glm/vec2.hpp>

#endif //SUNNYLAND_COLLIDER_H

namespace engine::physics {

    enum  class ColliderType {
        NONE,
        AABB,
        CIRCLE
    };


    class Collider {

    protected:
        glm::vec2 aabb_size_ = {0.0f,0.0f}; //最小包围盒

    public:
        virtual ~Collider() = default;
        virtual ColliderType getColliderType() const = 0;

        void setAABBsize(const glm::vec2 &aabb_size){aabb_size_ = aabb_size;};
        const glm::vec2 &getAABBSize() const{return aabb_size_;};
    };

    class AABBCollider final : public Collider {

    private:
        glm::vec2 size_ = {0.0f,0.0f};

    public:
        explicit AABBCollider(const glm::vec2& size):size_(size){setAABBsize(size);}
        ~AABBCollider() override = default;

        ColliderType getColliderType()const override{return ColliderType::AABB;}
        void setSize(glm::vec2 size){size_ = size;aabb_size_ = size;}
        const glm::vec2& getSize() const{return size_;}
    };

    class CircleCollider final : public Collider {

    private:
        float radius_ = {0.0f};

    public:
        explicit  CircleCollider(float radius) : radius_(radius){setAABBsize({radius*2,radius*2});}
        ~CircleCollider() override = default;

        ColliderType getColliderType() const override{return ColliderType::CIRCLE;}
        void setRadius(float radius){radius_ = radius;}
        float getRadius(){return radius_;}
    };


}

