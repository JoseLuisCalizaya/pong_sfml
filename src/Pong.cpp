#include "Pong.hpp"

#include "Config.hpp"

#include <algorithm>

Pong::Pong():
    leftPaddleY((config::WINDOW_HEIGHT-config::PADDLE_HEIGHT)/2.f),
    rightPaddleY((config::WINDOW_HEIGHT-config::PADDLE_HEIGHT)/2.f),
    ballPosition({config::WINDOW_WIDTH/2.f, config::WINDOW_HEIGHT/2.f}),
    ballVelocity({config::BALL_SPEED,config::BALL_SPEED*0.6f})
{};

void Pong::update(float dt, const Input& input){

    const float dirLeft = (input.leftDown?1.f:0.f)-(input.leftUp?1.f:0.f);
    const float dirRight = (input.rightDown?1.f:0.f)-(input.rightUp?1.f:0.f);

    leftPaddleY += dirLeft*config::PADDLE_SPEED *dt;
    rightPaddleY += dirRight*config::PADDLE_SPEED*dt;

    const float maxY =static_cast<float>(config::WINDOW_HEIGHT)-config::PADDLE_HEIGHT;
    leftPaddleY = std::clamp(leftPaddleY,0.f,maxY);
    rightPaddleY = std::clamp(rightPaddleY,0.f,maxY);

    ballPosition+=ballVelocity*dt;
}