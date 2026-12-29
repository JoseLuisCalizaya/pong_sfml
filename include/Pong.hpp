#pragma once

#include <SFML/System/Vector2.hpp>

struct Input{
    bool leftUp = false;
    bool leftDown = false;
    bool rightUp = false;
    bool rightDown = false;
};

class Pong{
    public:
        Pong();
        void update(float dt,const Input &input);
        float getLeftPaddleY() const {return leftPaddleY;}
        float getRightPaddleY() const {return rightPaddleY;}
        const sf::Vector2f& getBallPosition() const {return ballPosition;}

    private:
        float leftPaddleY;
        float rightPaddleY;
        sf::Vector2f ballPosition;
        sf::Vector2f ballVelocity;
};