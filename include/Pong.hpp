#pragma once

#include <SFML/System/Vector2.hpp>

#include <random>

struct Input {
    bool leftUp = false;
    bool leftDown = false;
    bool rightUp = false;
    bool rightDown = false;
};

class Pong {
public:
    enum class State {
        Playing,
        GameOver
    };

    Pong();

    void update(float dt, const Input& input);
    void resetMatch();

    float getLeftPaddleY() const { return leftPaddleY; }
    float getRightPaddleY() const { return rightPaddleY; }
    const sf::Vector2f& getBallPosition() const { return ballPosition; }
    int getLeftScore() const { return leftScore; }
    int getRightScore() const { return rightScore; }
    bool isGameOver() const { return state == State::GameOver; }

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
    State state;
    std::mt19937 rng;
};
