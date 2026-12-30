#include "Game.hpp"

#include "Config.hpp"

#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <algorithm>
#include <optional>
#include <stdexcept>
#include <string>

namespace {
    void centerText(sf::Text& text, float x, float y)
    {
        const sf::FloatRect bounds = text.getLocalBounds();
        text.setOrigin({bounds.position.x + bounds.size.x / 2.f,
                        bounds.position.y + bounds.size.y / 2.f});
        text.setPosition({x, y});
    }
}

Game::Game()
    : window(sf::VideoMode({config::WINDOW_WIDTH, config::WINDOW_HEIGHT}),
             "Pong",
             sf::Style::Titlebar | sf::Style::Close)
{
    window.setFramerateLimit(config::FRAME_RATE_LIMIT);

    if (!font.openFromFile("assets/fonts/DejaVuSans.ttf"))
    {
        throw std::runtime_error("No se pudo cargar la fuente assets/fonts/DejaVuSans.ttf");
    }
}

void Game::run()
{
    while (window.isOpen())
    {
        handleEvents();
        const float dt = std::min(clock.restart().asSeconds(), config::MAX_DELTA_TIME);
        pong.update(dt, readInput());
        render();
    }
}

void Game::handleEvents()
{
    while (const std::optional event = window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
        {
            window.close();
        }
        else if (const auto* key = event->getIf<sf::Event::KeyPressed>())
        {
            if (key->code == sf::Keyboard::Key::Escape)
            {
                window.close();
            }
            else if ((key->code == sf::Keyboard::Key::Enter ||
                      key->code == sf::Keyboard::Key::Space) &&
                     pong.isGameOver())
            {
                pong.resetMatch();
            }
        }
    }
}

Input Game::readInput() const
{
    Input input;
    input.leftUp = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W);
    input.leftDown = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S);
    input.rightUp = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up);
    input.rightDown = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down);
    return input;
}

void Game::render()
{
    window.clear(sf::Color(15, 23, 42));
    drawCourt();
    drawScores();
    if (pong.isGameOver())
    {
        drawGameOver();
    }
    window.display();
}

void Game::drawCourt()
{
    const float centerX = config::WINDOW_WIDTH / 2.f;

    sf::RectangleShape dash({config::CENTER_LINE_WIDTH, config::DASH_HEIGHT});
    dash.setFillColor(sf::Color(100, 116, 139));
    for (float y = 0.f; y < config::WINDOW_HEIGHT; y += config::DASH_HEIGHT + config::DASH_GAP)
    {
        dash.setPosition({centerX - config::CENTER_LINE_WIDTH / 2.f, y});
        window.draw(dash);
    }

    sf::RectangleShape leftPaddle({config::PADDLE_WIDTH, config::PADDLE_HEIGHT});
    leftPaddle.setFillColor(sf::Color(56, 189, 248));
    leftPaddle.setPosition({config::PADDLE_MARGIN, pong.getLeftPaddleY()});
    window.draw(leftPaddle);

    sf::RectangleShape rightPaddle({config::PADDLE_WIDTH, config::PADDLE_HEIGHT});
    rightPaddle.setFillColor(sf::Color(251, 113, 133));
    rightPaddle.setPosition({config::WINDOW_WIDTH - config::PADDLE_MARGIN - config::PADDLE_WIDTH,
                             pong.getRightPaddleY()});
    window.draw(rightPaddle);

    sf::CircleShape ball(config::BALL_RADIUS);
    ball.setOrigin({config::BALL_RADIUS, config::BALL_RADIUS});
    ball.setFillColor(sf::Color(241, 245, 249));
    ball.setPosition(pong.getBallPosition());
    window.draw(ball);
}

void Game::drawScores()
{
    const float centerX = config::WINDOW_WIDTH / 2.f;

    sf::Text leftScore(font, std::to_string(pong.getLeftScore()), 48);
    leftScore.setFillColor(sf::Color(56, 189, 248));
    centerText(leftScore, centerX - 80.f, 56.f);
    window.draw(leftScore);

    sf::Text rightScore(font, std::to_string(pong.getRightScore()), 48);
    rightScore.setFillColor(sf::Color(251, 113, 133));
    centerText(rightScore, centerX + 80.f, 56.f);
    window.draw(rightScore);
}

void Game::drawGameOver()
{
    const bool leftWon = pong.getLeftScore() >= config::WINNING_SCORE;
    const std::string message = leftWon ? "¡Gana el jugador 1!" : "¡Gana el jugador 2!";
    const float centerX = config::WINDOW_WIDTH / 2.f;
    const float centerY = config::WINDOW_HEIGHT / 2.f;

    sf::Text title(font, message, 46);
    title.setFillColor(sf::Color(241, 245, 249));
    centerText(title, centerX, centerY - 20.f);
    window.draw(title);

    sf::Text hint(font, "Enter para jugar de nuevo", 22);
    hint.setFillColor(sf::Color(148, 163, 184));
    centerText(hint, centerX, centerY + 40.f);
    window.draw(hint);
}
