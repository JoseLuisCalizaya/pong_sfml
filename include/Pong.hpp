#pragma once

#include <SFML/System/Vector2.hpp>

#include <random>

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

        int getLeftScore() const { return leftScore;}
        int getRightScore() const {return rightScore;}

    private:

        void serve();
        void bounceOffWalls();
        void bounceOffPaddles();
        void deflectBall(float paddleY, float ballX, int directionX);
        void checkScore();
        
        float leftPaddleY;
        float rightPaddleY;
        sf::Vector2f ballPosition;
        sf::Vector2f ballVelocity;
        int leftScore;
        int rightScore;
        std::mt19937 rng;

};