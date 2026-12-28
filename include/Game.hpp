#pragma once

#include <SFML/Graphics/RenderWindow.hpp>

class Game{
    public:
        Game();
        void run();
    private:
        void handleEvents();
        void render();

        static constexpr unsigned int WINDOW_WIDTH = 800;
        static constexpr unsigned int WINDOW_HEIGHT = 600;
        static constexpr unsigned int FRAME_RATE_LIMIT = 60;

        sf::RenderWindow window;
};