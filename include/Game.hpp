#pragma once

#include <SFML/Graphics/RenderWindow.hpp>

class Game{
    public:
        Game();
        void run();
    private:
        void handleEvents();
        void render();
        void drawCourt();
        sf::RenderWindow window;
};