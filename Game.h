#pragma once

#include<SFML/Graphics.hpp>
#include <SFML/System/Err.hpp>
#include <vector>
#include <array>
#include "Menu.h"


class Game {
public:
    Game();
    void run();

private:

    // Current piece
    struct Tetromino {
        int type; // 0-6 for different shapes
        int rotation; // 0-3
        sf::Vector2i position; // grid position
    } m_currentPiece;

    struct LineClearAnimation {
        int y;
        float timer;
        bool active;
    };
    void processEvents();
    void update(float deltaTime);
    void render();
    void resetGame();
    void spawnTetromino();
    void rotateTetromino(bool clockwise = true);
    bool isValidPosition();
    void handleInput();
    void checkLineClears();
    void dropTetromino();
    void lockTetromino();
    void drawGrid();
    void drawTetromino();
    void drawNextPiece();
    void drawGhostPiece();
    void drawUI();
    bool isValidPosition(const Tetromino& piece);
    void drawUIPanel(float x, float y, float w, float h, sf::Color fill, sf::Color outline);
 
    void UIButtons();
    //void drawNextPiecePanel(float x, float y, float w, float h);
    //void drawHoldPiecePanel(float x, float y, float w, float h);
    // Constants
    static constexpr int GRID_WIDTH = 10;
    static constexpr int GRID_HEIGHT = 20;
    static constexpr int GRID_SIZE = 30; // pixels per grid cell
    static constexpr int VISIBLE_HEIGHT = 20; // visible rows

    const int UI_MARGIN = 20; // Space from window edge
    const int UI_WIDTH = 280; // Width of right panel
    const int SECTION_GAP = 30; // Space between sections

    // Game state
    sf::RenderWindow m_window;
    std::vector<std::vector<int>> m_grid; // 0 = empty, 1-7 = tetromino type
    
    
    std::unique_ptr<Menu> m_menu;
    bool m_inMenu = true;
    // Game data
    int m_nextPiece;
    int m_score;
    int m_level;
    float m_dropTimer;
    bool m_gameOver;
    bool m_paused = false;
    sf::FloatRect m_menuButtonBounds;
    sf::FloatRect m_pauseButtonBounds;
    sf::FloatRect m_restartButtonBounds;
    bool m_ghostPieceEnabled = true;
    int m_startLevel = 1;
    // SFML resources
    sf::Font m_font;
    std::array<sf::Color, 8> m_colors;
};