#include "Pong.hpp"

#include "Config.hpp"

#include <SFML/Graphics/Rect.hpp>

#include <algorithm>
#include <cmath>

Pong::Pong()
    : leftPaddleY((config::WINDOW_HEIGHT - config::PADDLE_HEIGHT) / 2.f),
      rightPaddleY((config::WINDOW_HEIGHT - config::PADDLE_HEIGHT) / 2.f),
      ballPosition({config::WINDOW_WIDTH / 2.f, config::WINDOW_HEIGHT / 2.f}),
      ballVelocity(),
      leftScore(0),
      rightScore(0),
      state(State::Playing),
      rng(std::random_device{}())
{
    serve();
}

void Pong::update(float dt, const Input& input)
{
    if (state == State::GameOver)
    {
        return;
    }

    const float dirLeft = (input.leftDown ? 1.f : 0.f) - (input.leftUp ? 1.f : 0.f);
    const float dirRight = (input.rightDown ? 1.f : 0.f) - (input.rightUp ? 1.f : 0.f);

    leftPaddleY += dirLeft * config::PADDLE_SPEED * dt;
    rightPaddleY += dirRight * config::PADDLE_SPEED * dt;

    const float maxY = static_cast<float>(config::WINDOW_HEIGHT) - config::PADDLE_HEIGHT;
    leftPaddleY = std::clamp(leftPaddleY, 0.f, maxY);
    rightPaddleY = std::clamp(rightPaddleY, 0.f, maxY);

    ballPosition += ballVelocity * dt;

    bounceOffWalls();
    bounceOffPaddles();
    checkScore();
}

void Pong::resetMatch()
{
    leftScore = 0;
    rightScore = 0;
    state = State::Playing;
    serve();
}

void Pong::serve()
{
    ballPosition = {config::WINDOW_WIDTH / 2.f, config::WINDOW_HEIGHT / 2.f};

    std::uniform_int_distribution<int> directionDistribution(0, 1);
    const int directionX = directionDistribution(rng) == 0 ? -1 : 1;

    std::uniform_real_distribution<float> angleDistribution(-config::BALL_SERVE_ANGLE,
                                                            config::BALL_SERVE_ANGLE);
    const float angle = angleDistribution(rng);

    ballVelocity = {directionX * config::BALL_SPEED * std::cos(angle),
                    config::BALL_SPEED * std::sin(angle)};
}

void Pong::bounceOffWalls()
{
    const float topLimit = config::BALL_RADIUS;
    const float bottomLimit = static_cast<float>(config::WINDOW_HEIGHT) - config::BALL_RADIUS;

    if (ballPosition.y < topLimit)
    {
        ballPosition.y = topLimit;
        ballVelocity.y = std::abs(ballVelocity.y);
    }
    else if (ballPosition.y > bottomLimit)
    {
        ballPosition.y = bottomLimit;
        ballVelocity.y = -std::abs(ballVelocity.y);
    }
}

void Pong::bounceOffPaddles()
{
    const sf::FloatRect ballRect(
        {ballPosition.x - config::BALL_RADIUS, ballPosition.y - config::BALL_RADIUS},
        {config::BALL_RADIUS * 2.f, config::BALL_RADIUS * 2.f});

    const float leftPaddleX = config::PADDLE_MARGIN;
    const float rightPaddleX = config::WINDOW_WIDTH - config::PADDLE_MARGIN - config::PADDLE_WIDTH;

    const sf::FloatRect leftPaddleRect({leftPaddleX, leftPaddleY},
                                       {config::PADDLE_WIDTH, config::PADDLE_HEIGHT});
    const sf::FloatRect rightPaddleRect({rightPaddleX, rightPaddleY},
                                        {config::PADDLE_WIDTH, config::PADDLE_HEIGHT});

    if (ballVelocity.x < 0.f && ballRect.findIntersection(leftPaddleRect))
    {
        deflectBall(leftPaddleY, leftPaddleX + config::PADDLE_WIDTH + config::BALL_RADIUS, 1);
    }
    else if (ballVelocity.x > 0.f && ballRect.findIntersection(rightPaddleRect))
    {
        deflectBall(rightPaddleY, rightPaddleX - config::BALL_RADIUS, -1);
    }
}

void Pong::deflectBall(float paddleY, float ballX, int directionX)
{
    ballPosition.x = ballX;

    const float paddleCenterY = paddleY + config::PADDLE_HEIGHT / 2.f;
    const float offset = std::clamp(
        (ballPosition.y - paddleCenterY) / (config::PADDLE_HEIGHT / 2.f), -1.f, 1.f);
    const float angle = offset * config::BALL_MAX_BOUNCE_ANGLE;

    const float currentSpeed = std::hypot(ballVelocity.x, ballVelocity.y);
    const float speed = std::min(currentSpeed * config::BALL_SPEED_UP, config::BALL_MAX_SPEED);

    ballVelocity = {directionX * speed * std::cos(angle), speed * std::sin(angle)};
}

void Pong::checkScore()
{
    if (ballPosition.x + config::BALL_RADIUS < 0.f)
    {
        rightScore++;
    }
    else if (ballPosition.x - config::BALL_RADIUS > config::WINDOW_WIDTH)
    {
        leftScore++;
    }
    else
    {
        return;
    }

    if (leftScore >= config::WINNING_SCORE || rightScore >= config::WINNING_SCORE)
    {
        state = State::GameOver;
    }
    else
    {
        serve();
    }
}
