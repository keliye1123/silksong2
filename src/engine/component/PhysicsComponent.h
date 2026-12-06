//
// Created by 25738 on 2026/11/10.
//

#ifndef SUNNYLAND_PHSICSCOMPONENT_H
#define SUNNYLAND_PHSICSCOMPONENT_H

#include <glm/vec2.hpp>

#include "Component.h"

namespace engine::physics {
    class PhysicsEngine;
}

namespace engine::component {
    class TransfromComponent;

    class PhysicsComponent final: public Component{

    private:
        physics::PhysicsEngine* physics_engine_ = nullptr;
        TransfromComponent* transfrom_ = nullptr;

        glm::vec2 velocity_ = glm::vec2(0.0f);
        glm::vec2 force_ = glm::vec2(0.0f);
        float mass_ = 0.0f;
        bool use_gravity_ = true;
        bool enable_ = true;

        //碰撞状态标志
        bool collided_below_ = false;   //着地标志
        bool collided_above_ = false;
        bool collided_left_ = false;
        bool collided_right_ = false;
    	bool collided_ladder_ = false;

    public:
        PhysicsComponent(physics::PhysicsEngine* physics_engine,bool use_gravity = true,float mass = 1.0f);
        ~PhysicsComponent() override = default;

        PhysicsComponent(PhysicsComponent&&) = delete;
        PhysicsComponent(const PhysicsComponent&) = delete;
        PhysicsComponent& operator=(PhysicsComponent&&) = delete;
        PhysicsComponent& operator=(PhysicsComponent&) = delete;

        void addForce(const glm::vec2& force){force_ += force;}
        void clearForce(){force_ = glm::vec2(0.0f);}
        [[nodiscard]] bool isEnable()const{return enable_;}
        [[nodiscard]] bool isUseGravity()const{return use_gravity_;}

        void setVelocity(glm::vec2 velocity){velocity_ = velocity;}
        void setVelocityX(float x) {velocity_.x = x;}
        void setVelocityY(float y) {velocity_.y = y;}
        void setMass(float mass){mass_ = mass;}
        void setForce(glm::vec2 force){force_ = force;}
        void setEnable(bool enable){enable_ = enable;}
        void setUseGravity(bool use){use_gravity_ = use;}
        [[nodiscard]] glm::vec2 getVelocity() const{return velocity_;}
        [[nodiscard]] float getVelocityX() const{return velocity_.x;}
        [[nodiscard]] float getVelocityY() const{return velocity_.y;}
        [[nodiscard]] float getMass()const{return mass_;}
        [[nodiscard]] glm::vec2 getForce()const{return force_;}
        [[nodiscard]] TransfromComponent* getTransform()const{return transfrom_;}

        //碰撞状态的访问与修改
        void resetCollisionFlags() {
            collided_below_ = false;
            collided_above_ = false;
            collided_left_ = false;
            collided_right_ = false;
        	collided_ladder_ = false;
        }

        void setCollidedBelow(bool collided){collided_below_ = collided;}
        void setCollidedAbove(bool collided){collided_above_ = collided;}
        void setCollidedLeft(bool collided){collided_left_ = collided;}
        void setCollidedRight(bool collided){collided_right_ = collided;}
		void setCollidedLadder(bool collided){collided_ladder_ = collided;}

        [[nodiscard]] bool hasCollidedBelow()const{return collided_below_;}
        [[nodiscard]] bool hasCollidedAbove()const{return collided_above_;}
        [[nodiscard]] bool hasCollidedLeft()const{return collided_left_;}
        [[nodiscard]] bool hasCollidedRight()const{return collided_right_;}
    	bool hasCollidedLadder()const{return collided_ladder_;}

        void init() override;

    private:
        void handleInput() override{};
        void update(float dt) override{}
        void render() override{};
        void clean() override;

    };

}




#endif //SUNNYLAND_PHSICSCOMPONENT_H
