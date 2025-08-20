#include <SFML/Graphics.hpp>
#include "Game.h"
int main() {
    // Suppress SFML internal errors
    sf::err().rdbuf(nullptr);

    try {
        Game game;
        game.run();
    }
    catch (const std::exception& e) {
        //sf::cerr << "Fatal error: " << e.what() << std::endl;
        
        return 1;
    }
    return 0;
}