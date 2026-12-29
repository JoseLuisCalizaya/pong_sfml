#include "Game.hpp"
#include "Config.hpp"

#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <algorithm>
#include <optional>

Game::Game()
    : window(sf::VideoMode({config::WINDOW_WIDTH,config::WINDOW_HEIGHT}),
            "Pong",
            sf::Style::Titlebar | sf::Style::Close)

{
    window.setFramerateLimit(config::FRAME_RATE_LIMIT);
}

void Game::run()
{
    while(window.isOpen()){

        handleEvents();
        const float dt = std::min(clock.restart().asSeconds(), config::MAX_DELTA_TIME);
        pong.update(dt,readInput());
        render();
    }
}

void Game::handleEvents(){
    while(const std::optional event = window.pollEvent())
    {
        if(event->is<sf::Event::Closed>()){
            window.close();
        }else if(const auto* key = event->getIf<sf::Event::KeyPressed>()){
            if(key->code == sf::Keyboard::Key::Escape)
                window.close();
        }
    }
}

void Game::render(){
    window.clear(sf::Color(15,23,42));
    drawCourt();
    window.display();
}

Input Game::readInput()const
{
    Input input;
    input.leftUp = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W);
    input.leftDown = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S);
    input.rightUp = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up);
    input.rightDown = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down);
    return input;
}



void Game::drawCourt(){
    const float centerX = config::WINDOW_WIDTH/2.f;

    //cuadrilatero
    sf::RectangleShape dash(
        {config::CENTER_LINE_WIDTH, config::DASH_HEIGHT}
    );
    dash.setFillColor(sf::Color(100,116,139));

    for(float y=0.f;y<config::WINDOW_HEIGHT;y+=config::DASH_HEIGHT + config::DASH_GAP)
    {
        dash.setPosition({centerX-config::CENTER_LINE_WIDTH/2.f,y});
        window.draw(dash);
    }

    //rectangulo izquierdo
    sf::RectangleShape leftPaddle(
        {config::PADDLE_WIDTH,config::PADDLE_HEIGHT}
    );
    leftPaddle.setFillColor(sf::Color(56,189,248));
    leftPaddle.setPosition({config::PADDLE_MARGIN, pong.getLeftPaddleY()});
    window.draw(leftPaddle);

    //rectangulo derecho
    sf::RectangleShape rightPaddle(
        {config::PADDLE_WIDTH,config::PADDLE_HEIGHT}
    );
    rightPaddle.setFillColor(sf::Color(251,113,133));
    rightPaddle.setPosition(
        {
            config::WINDOW_WIDTH-config::PADDLE_MARGIN-config::PADDLE_WIDTH,
            pong.getRightPaddleY()
        }
    );
    window.draw(rightPaddle);


    //bola de juego
    sf::CircleShape ball(config::BALL_RADIUS);
    ball.setFillColor(sf::Color(241,245,249));
    ball.setOrigin({config::BALL_RADIUS,config::BALL_RADIUS});
    ball.setPosition(pong.getBallPosition());
    window.draw(ball);
}