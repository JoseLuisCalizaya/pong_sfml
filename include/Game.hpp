#pragma once

#include "Pong.hpp"

#include <SFML/Graphics/RenderWindow.hpp>
#include<SFML/System/Clock.hpp>

class Game{
    public:
        Game();
        void run();
    private:
        Input readInput() const;
        void handleEvents();
        void render();
        void drawCourt();
        sf::RenderWindow window;
        Pong pong; 
        sf::Clock clock;
};