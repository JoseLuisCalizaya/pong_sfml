#include "Game.hpp"

#include <SFML/Window/Event.hpp>
#include <optional>

Game::Game()
    : window(sf::VideoMode({WINDOW_WIDTH,WINDOW_HEIGHT}),
            "Pong",
            sf::Style::Titlebar | sf::Style::Close)

{
    window.setFramerateLimit(FRAME_RATE_LIMIT);
}

void Game::run()
{
    while(window.isOpen()){
        handleEvents();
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
    window.display();
}