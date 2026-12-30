#pragma once

#include "Pong.hpp"

#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Clock.hpp>

class Game {
public:
    Game();
    void run();

private:
    void handleEvents();
    Input readInput() const;
    void render();
    void drawCourt();
    void drawScores();
    void drawGameOver();

    sf::RenderWindow window;
    sf::Font font;
    Pong pong;
    sf::Clock clock;
};
