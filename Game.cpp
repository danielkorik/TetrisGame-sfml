#include "Game.h"
#include <iostream>
#include <random>
#include <cmath>
#include <SFML/System/Err.hpp>


// Tetromino definitions: Each piece has 4 possible rotations. Each rotation is a vector of 4 blocks.
// Each block is an offset (x, y) from the origin of the piece.
const std::vector<std::vector<std::vector<sf::Vector2i>>> TETROMINOES = {
    // I piece
    {
        {{-1, 0}, {0, 0}, {1, 0}, {2, 0}},    // Rotation 0 ( Horizontal ) 
        {{0, -1}, {0, 0}, {0, 1}, {0, 2}},    // Rotation 1 ( Vertical )
        {{-1, 0}, {0, 0}, {1, 0}, {2, 0}},    // Rotation 2 ( Horizontal )
        {{0, -1}, {0, 0}, {0, 1}, {0, 2}}     // Rotation 3 ( Vertical ) 
    },
    // J piece
    {
        {{-1, -1}, {-1, 0}, {0, 0}, {1, 0}},
        {{1, -1}, {0, -1}, {0, 0}, {0, 1}},
        {{-1, 0}, {0, 0}, {1, 0}, {1, 1}},
        {{0, -1}, {0, 0}, {0, 1}, {-1, 1}}
    },
    // L piece
    {
        {{-1, 0}, {0, 0}, {1, 0}, {1, -1}},
        {{0, -1}, {0, 0}, {0, 1}, {1, 1}},
        {{-1, 1}, {-1, 0}, {0, 0}, {1, 0}},
        {{-1, -1}, {0, -1}, {0, 0}, {0, 1}}
    },
    // O piece (always same rotation)
    {
        {{0, 0}, {1, 0}, {0, 1}, {1, 1}},
        {{0, 0}, {1, 0}, {0, 1}, {1, 1}},
        {{0, 0}, {1, 0}, {0, 1}, {1, 1}},
        {{0, 0}, {1, 0}, {0, 1}, {1, 1}}
    },
    // S piece
    {
        {{0, -1}, {1, -1}, {-1, 0}, {0, 0}},
        {{0, -1}, {0, 0}, {1, 0}, {1, 1}},
        {{0, 0}, {1, 0}, {-1, 1}, {0, 1}},
        {{-1, -1}, {-1, 0}, {0, 0}, {0, 1}}
    },
    // T piece
    {
        {{0, -1}, {-1, 0}, {0, 0}, {1, 0}},
        {{0, -1}, {0, 0}, {1, 0}, {0, 1}},
        {{-1, 0}, {0, 0}, {1, 0}, {0, 1}},
        {{0, -1}, {-1, 0}, {0, 0}, {0, 1}}
    },
    // Z piece
    {
        {{-1, -1}, {0, -1}, {0, 0}, {1, 0}},
        {{1, -1}, {1, 0}, {0, 0}, {0, 1}},
        {{-1, 0}, {0, 0}, {0, 1}, {1, 1}},
        {{0, -1}, {0, 0}, {-1, 0}, {-1, 1}}
    }
};
/*
   Game constructor - Init the game window and the game state.
   creates the sfml window with calculated dimensions based on grid size.
   init the color platette for tetrominoes
   loads the font for UI elements
   Calls resetGame() to set up initial game state

   */
Game::Game() :
    m_window(sf::VideoMode(GRID_WIDTH* GRID_SIZE + 300, VISIBLE_HEIGHT* GRID_SIZE), "Modern Tetris"), m_grid(GRID_HEIGHT, std::vector<int>(GRID_WIDTH, 0)),
    m_score(0),
    m_level(1),
    m_dropTimer(0.0f),
    m_gameOver(false),
    m_inMenu(true)
{
    //ensure proper window
    std::cout << "Window created: "
        << m_window.getSize().x << "x"
        << m_window.getSize().y << "\n";


    // Initialize colors
    m_colors = {
        sf::Color::Transparent, // 0 - empty
        sf::Color::Cyan,         // 1 - I
        sf::Color::Blue,         // 2 - J
        sf::Color(255, 165, 0),  // 3 - L (orange)
        sf::Color::Yellow,       // 4 - O
        sf::Color::Green,        // 5 - S
        sf::Color::Magenta,      // 6 - T
        sf::Color::Red           // 7 - Z
    };
    //load font for UI elements 

    if (!m_font.loadFromFile("ArialCEItalic.ttf")) {
        std::cerr << "Failed to load ArialCEItalic.ttf\n";
        if (!m_font.loadFromFile("timesnewarial.ttf")) {
            throw std::runtime_error("Could not load any font from Resources");
        }
    }
    m_menu = std::make_unique<Menu>(m_window, m_font);



    // Initialize game
    resetGame();
}
/*
    Main game loop
    Runs continously while the game window is open
    Measures frame time with sf::Cloack
    Processes events, updates the game state, and render the frames
*/
void Game::run() {
    m_window.setFramerateLimit(60);
    std::cout << "Game started successfully\n";
    std::cout << "Window size: "
        << m_window.getSize().x << "x"
        << m_window.getSize().y << "\n";
    //needed for measuring the frame time 
    sf::Clock clock;

    while (m_window.isOpen()) {
        //getting the time since the last frame
        float deltaTime = clock.restart().asSeconds();

        //handle user input
        processEvents();

        if (!m_gameOver && !m_inMenu && !m_paused) {
            //update game state
            update(deltaTime);
        }
        //Draw everything
        render();
    }
}
/**
* Process SFML events
* Handles window close events
* Processes keyboard input when the user press any key
*/
void Game::processEvents() {
    sf::Event event;
    while (m_window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            m_window.close();
        }

        if (m_inMenu) {
            m_menu->handleInput(event);



            // ✅ Handle mouse click on Play
            if (m_menu->wasPlayClicked()) {
                m_inMenu = false;
                m_menu->clearPlayClick();
                resetGame();
            }

        }
        else {
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Escape) {
                    m_inMenu = true;
                    resetGame();
                }
                else if (event.key.code == sf::Keyboard::P) {
                    m_paused = !m_paused;  // Toggle pause on/off

                }
                else {
                    handleInput();

                }
            }
            if (!m_inMenu && event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2f mousePos = m_window.mapPixelToCoords(sf::Mouse::getPosition(m_window));
                if (m_pauseButtonBounds.contains(mousePos)) {
                    m_paused = !m_paused;
                }
                else if (m_menuButtonBounds.contains(mousePos)) {
                    m_inMenu = true;
                    resetGame();
                }
                else if (m_restartButtonBounds.contains(mousePos)) {
                    resetGame();
                }
            }
        }
    }
}


/**
* Updates the game states
* param teh deltatime Time since last update in seconds
* Handles automatic tetromino dropping based on current level
* Manages the drop timer that controlls how often pieces fall
*/
void Game::update(float deltaTime) {
    // Handle automatic dropping
    m_dropTimer += deltaTime;

    float dropInterval = 1.0f / (m_level * 0.5f + 0.5f); // Speed increases with level

    //when the timer exceeds interval then drop the piece and reset timer
    if (m_dropTimer >= dropInterval) {
        dropTetromino();
        m_dropTimer = 0.0f;
    }
}
/**
* Renders the game frame
* clears the window, draws all game elements and displays them
* Includes depug outputs for each render step
*/
void Game::render() {
    m_window.clear(sf::Color(30, 30, 50)); // Dark blue background

    try {
        if (m_inMenu) {
            m_window.clear(sf::Color(20, 20, 30));
            m_menu->draw();
            m_window.display();
            return;
        }

        drawGrid();
        if (m_ghostPieceEnabled) {
            drawGhostPiece();
        }
        drawTetromino();
        drawNextPiece();
        drawUI();
    }
    catch (const std::exception& e) {
        std::cerr << "Rendering exception: " << e.what() << "\n";
    }

    if (m_paused) {
        sf::Text pauseText("PAUSED", m_font, 48);
        pauseText.setFillColor(sf::Color::White);
        pauseText.setStyle(sf::Text::Bold);
        sf::FloatRect textRect = pauseText.getLocalBounds();
        pauseText.setOrigin(textRect.width / 2, textRect.height / 2);
        pauseText.setPosition(m_window.getSize().x / 2, m_window.getSize().y / 2);
        m_window.draw(pauseText);
    }

    m_window.display();
}







/**
 * Resets the game to initial state
 * Clears the game grid
 * Resets score, level, and game state variables
 * Generates new initial pieces
 */

void Game::resetGame() {
    // Clear the grid by setting all cells to 0 (empty)

    for (int y = 0; y < GRID_HEIGHT; y++) {
        for (int x = 0; x < GRID_WIDTH; x++) {
            m_grid[y][x] = 0;
        }
    }

    // Reset game state with menu settings
    m_score = 0;
    m_level = m_menu->getStartLevel(); // Use setting from menu
    m_dropTimer = 0.0f;
    m_gameOver = false;
    //m_canHold = true;
    m_ghostPieceEnabled = m_menu->isGhostPieceEnabled();

    // Initialize random number generation for pieces
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, 6);

    // Generate first next piece and spawn initial piece
    m_nextPiece = dist(gen);
    spawnTetromino();
}
/**
 * Spawns a new tetromino at the top of the grid
 * Sets current piece to the next piece
 * Generates a new random next piece
 * Checks if spawn causes game over (collision at spawn)
 */
void Game::spawnTetromino() {
    // Set current piece to next piece
    m_currentPiece.type = m_nextPiece;
    m_currentPiece.rotation = 0;
    m_currentPiece.position = sf::Vector2i(GRID_WIDTH / 2 - 1, 0);

    // Generate new next piece
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, 6);
    m_nextPiece = dist(gen);


    // Check if game over
    if (!isValidPosition()) {
        m_gameOver = true;
    }
}
/**
 * Checks if current tetromino is in a valid position
 * return True if position is valid, false if colliding or out of bounds
 */
bool Game::isValidPosition() {
    const auto& shape = TETROMINOES[m_currentPiece.type][m_currentPiece.rotation];

    for (const auto& block : shape) {
        int x = m_currentPiece.position.x + block.x;
        int y = m_currentPiece.position.y + block.y;

        // Check boundaries
        if (x < 0 || x >= GRID_WIDTH || y >= GRID_HEIGHT) {
            return false;
        }

        // Check if collides with placed blocks
        if (y >= 0 && m_grid[y][x] != 0) {
            return false;
        }
    }

    return true;
}
/**
 * Checks if a given tetromino would be in a valid position
 * @param piece Tetromino to check
 * @return True if position is valid, false otherwise
 * Overloaded version for checking hypothetical positions
 */
bool Game::isValidPosition(const Tetromino& piece) {
    const auto& shape = TETROMINOES[piece.type][piece.rotation];

    for (const auto& block : shape) {
        int x = piece.position.x + block.x;
        int y = piece.position.y + block.y;

        // Boundary checks
        if (x < 0 || x >= GRID_WIDTH || y >= GRID_HEIGHT) return false;

        // Collision check
        if (y >= 0 && m_grid[y][x] != 0) return false;
    }

    return true;
}

/**
 * Rotates the current tetromino
 * param clockwise True for clockwise rotation, false for counter-clockwise
 * Performs wall kicks by reverting if rotation causes collision
 */
void Game::rotateTetromino(bool clockwise) {
    int originalRotation = m_currentPiece.rotation;

    // Calculate new rotation
    if (clockwise) {
        m_currentPiece.rotation = (m_currentPiece.rotation + 1) % 4;
    }
    else {
        // +3 is equivalent to -1 mod 4 for counter-clockwise
        m_currentPiece.rotation = (m_currentPiece.rotation + 3) % 4; // +3 is same as -1 mod 4
    }

    // If rotation causes collision, revert
    if (!isValidPosition()) {
        m_currentPiece.rotation = originalRotation;
    }
}
/**
 * Locks the current tetromino in place on the grid
 * Updates the grid with the piece's blocks
 * Checks for completed lines
 * Spawns a new tetromino
 */
void Game::lockTetromino() {
    const auto& shape = TETROMINOES[m_currentPiece.type][m_currentPiece.rotation];

    for (const auto& block : shape) {
        int x = m_currentPiece.position.x + block.x;
        int y = m_currentPiece.position.y + block.y;

        // Only place blocks that are on the grid
        if (y >= 0) {
            m_grid[y][x] = m_currentPiece.type + 1; // +1 because 0 is empty
        }
    }

    // Check for completed lines and spawn new piece
    checkLineClears();
    spawnTetromino();
}
/**
 * Moves the current tetromino down one space
 * Locks the piece if it can't move down further
 */
void Game::dropTetromino() {
    m_currentPiece.position.y++;

    if (!isValidPosition()) {
        m_currentPiece.position.y--;
        lockTetromino();
    }
}
/**
 * Handles keyboard input for game controls
 * Processes movement, rotation, hard drop, hold, and reset
 */
void Game::handleInput() {


    if (m_paused) return;

    // Handle keyboard input
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
        m_currentPiece.position.x--;
        if (!isValidPosition()) m_currentPiece.position.x++;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
        m_currentPiece.position.x++;
        if (!isValidPosition()) m_currentPiece.position.x--;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) {
        dropTetromino();
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) {
        rotateTetromino();
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Z)) {
        rotateTetromino(false); // Counter-clockwise
    }

    // Hard drop (Space key - drops instantly)
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space)) {
        // Move down until collision
        while (isValidPosition()) {
            m_currentPiece.position.y++;
        }
        // Move back up one and lock
        m_currentPiece.position.y--;
        lockTetromino();
    }
    // Reset game 
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::R)) {
        resetGame();
    }
}
/**
 * Checks for and clears completed lines
 * Updates score based on number of lines cleared
 * Adjusts level based on score
 */
void Game::checkLineClears() {
    int linesCleared = 0;

    // Check from bottom up
    for (int y = GRID_HEIGHT - 1; y >= 0; y--) {
        bool lineComplete = true;

        // Check if line is complete
        for (int x = 0; x < GRID_WIDTH; x++) {
            if (m_grid[y][x] == 0) {
                lineComplete = false;
                break;
            }
        }

        // Clear the line and move everything down
        if (lineComplete) {
            linesCleared++;

            // Move all rows above down
            for (int ny = y; ny > 0; ny--) {
                for (int x = 0; x < GRID_WIDTH; x++) {
                    m_grid[ny][x] = m_grid[ny - 1][x];
                }
            }

            // Clear top row
            for (int x = 0; x < GRID_WIDTH; x++) {
                m_grid[0][x] = 0;
            }

            // Since we moved everything down, check this row again
            y++;
        }
    }

    // Update score based on lines cleared
    if (linesCleared > 0) {
        // Standard Tetris scoring
        int points = 0;
        switch (linesCleared) {
        case 1: points = 100 * m_level; break;
        case 2: points = 300 * m_level; break;
        case 3: points = 500 * m_level; break;
        case 4: points = 800 * m_level; break; // Tetris!
        }
        m_score += points;

        // Level up every 1000 points
        m_level = 1 + m_score / 1000;
    }
}
/**
 * Draws the game grid
 * Renders each cell with appropriate color based on its state
 * Empty cells are dark, filled cells use tetromino colors
 */
void Game::drawGrid() {
    // Create a new RectangleShape for each cell to avoid state conflicts
    for (int y = 0; y < VISIBLE_HEIGHT; y++) {
        for (int x = 0; x < GRID_WIDTH; x++) {
            // Create a NEW rectangle for each cell
            sf::RectangleShape cell(sf::Vector2f(GRID_SIZE - 1, GRID_SIZE - 1));

            int cellType = m_grid[y][x];

            // Safeguard against invalid cell types
            if (cellType < 0 || cellType >= static_cast<int>(m_colors.size())) {
                cellType = 0;  // Default to empty
            }

            if (cellType > 0) {
                // Filled cell
                cell.setFillColor(m_colors[cellType]);
                cell.setOutlineThickness(1.f);
                cell.setOutlineColor(sf::Color(200, 200, 200, 100));
            }
            else {
                // Empty cell
                cell.setFillColor(sf::Color(50, 50, 70));  // Dark blue-gray
                cell.setOutlineThickness(0.5f);
                cell.setOutlineColor(sf::Color(100, 100, 100, 50));
            }

            cell.setPosition(x * GRID_SIZE, y * GRID_SIZE);
            m_window.draw(cell);
        }
    }
}
/**
 * Draws the current tetromino
 * Renders each block of the piece using its assigned color
 */
void Game::drawTetromino() {
    const auto& shape = TETROMINOES[m_currentPiece.type][m_currentPiece.rotation];

    for (const auto& pos : shape) {
        // Create NEW rectangle for each block
        sf::RectangleShape block(sf::Vector2f(GRID_SIZE - 1, GRID_SIZE - 1));

        int colorIndex = m_currentPiece.type + 1;
        if (colorIndex < 0 || colorIndex >= static_cast<int>(m_colors.size())) {
            colorIndex = 1;  // Default to cyan
        }

        block.setFillColor(m_colors[colorIndex]);
        block.setOutlineThickness(1.f);
        block.setOutlineColor(sf::Color::White);

        int x_pos = m_currentPiece.position.x + pos.x;
        int y_pos = m_currentPiece.position.y + pos.y;

        if (y_pos >= 0) {
            block.setPosition(x_pos * GRID_SIZE, y_pos * GRID_SIZE);
            m_window.draw(block);
        }
    }
}
/**
 * Draws the ghost piece (projection of where current piece will land)
 * Uses semi-transparent version of the piece's color
 */
void Game::drawGhostPiece() {
    // Create a copy of the current piece
    Tetromino ghost = m_currentPiece;

    // Find drop position
    while (isValidPosition(ghost)) {
        ghost.position.y++;
    }
    ghost.position.y--;

    // Draw each block
    const auto& shape = TETROMINOES[ghost.type][ghost.rotation];
    for (const auto& pos : shape) {
        sf::RectangleShape block(sf::Vector2f(GRID_SIZE - 2, GRID_SIZE - 2)); // Slightly smaller

        // Use a more visible ghost color
        sf::Color ghostColor = m_colors[ghost.type + 1];
        ghostColor.a = 80; // Set transparency (0-255)

        block.setFillColor(ghostColor);
        block.setOutlineThickness(1.f);
        block.setOutlineColor(sf::Color(200, 200, 200, 100));

        int x = ghost.position.x + pos.x;
        int y = ghost.position.y + pos.y;

        if (y >= 0) {
            block.setPosition(x * GRID_SIZE + 1, y * GRID_SIZE + 1); // Slight offset
            m_window.draw(block);
        }
    }
}

/**
 * Draws the next piece preview
 * Shows what piece will come after the current one
 */
void Game::drawNextPiece() {
    const int SECTION_GAP = 30;
    const int PANEL_HEADER_HEIGHT = 40;
    const int PREVIEW_AREA_HEIGHT = 160;

    // Panel position
    int panelX = GRID_WIDTH * GRID_SIZE + UI_MARGIN;
    int panelY = UI_MARGIN + 80 + SECTION_GAP + 80 + SECTION_GAP; // Below level panel

    // Draw the panel
    drawUIPanel(panelX - 10, panelY, UI_WIDTH, PANEL_HEADER_HEIGHT + PREVIEW_AREA_HEIGHT,
        sf::Color(20, 20, 40, 180), sf::Color::Magenta);

    // Draw "NEXT" text (centered in header)
    sf::Text nextText("NEXT", m_font, 24);
    nextText.setPosition(
        panelX + (UI_WIDTH - nextText.getLocalBounds().width) / 2,
        panelY + 10
    );
    nextText.setFillColor(sf::Color::White);
    m_window.draw(nextText);

    // Draw next piece preview
    const auto& shape = TETROMINOES[m_nextPiece][0];
    sf::RectangleShape block(sf::Vector2f(GRID_SIZE - 1, GRID_SIZE - 1));
    block.setFillColor(m_colors[m_nextPiece + 1]);
    block.setOutlineThickness(1.f);
    block.setOutlineColor(sf::Color::White);

    // Safety check
    if (m_nextPiece < 0 || m_nextPiece >= static_cast<int>(TETROMINOES.size())) {
        std::cerr << "Invalid next piece: " << m_nextPiece << "\n";
        return;
    }

    // Calculate preview area starting position
    float previewStartY = panelY + PANEL_HEADER_HEIGHT + 20; // 20px below header
    float previewCenterX = panelX + UI_WIDTH / 2;

    // Draw each block (centered horizontally)
    for (const auto& pos : shape) {
        block.setPosition(
            previewCenterX + (pos.x * GRID_SIZE) - (GRID_SIZE / 2),
            previewStartY + (pos.y + 1) * GRID_SIZE
        );
        m_window.draw(block);
    }
}
/**
*Draws the game UI elements
* Includes score, level, hold piece, and game over message
*/
void Game::drawUI() {
    const int UI_MARGIN = 20;
    const int UI_WIDTH = 280;
    const int SECTION_GAP = 30;
    const int PANEL_HEADER_HEIGHT = 40;

    // 1. Score Panel (Top)
    drawUIPanel(GRID_WIDTH * GRID_SIZE + UI_MARGIN - 10, UI_MARGIN,
        UI_WIDTH, 80, sf::Color(0, 0, 50, 200), sf::Color::Cyan);

    sf::Text scoreText("SCORE: " + std::to_string(m_score), m_font, 24);
    scoreText.setPosition(GRID_WIDTH * GRID_SIZE + UI_MARGIN * 2, UI_MARGIN + 25);
    scoreText.setFillColor(sf::Color::White);
    m_window.draw(scoreText);

    // 2. Level Panel (Below Score)
    drawUIPanel(GRID_WIDTH * GRID_SIZE + UI_MARGIN - 10,
        UI_MARGIN + 80 + SECTION_GAP,
        UI_WIDTH, 80, sf::Color(0, 0, 50, 200), sf::Color::Yellow);

    sf::Text levelText("LEVEL: " + std::to_string(m_level), m_font, 24);
    levelText.setPosition(GRID_WIDTH * GRID_SIZE + UI_MARGIN * 2,
        UI_MARGIN + 80 + SECTION_GAP + 25);
    levelText.setFillColor(sf::Color::White);
    m_window.draw(levelText);

    //to Draw the buttons on the ui 
    UIButtons();

    // 3. Next Piece Panel (Below Level)
    drawNextPiece(); // Uses the function above


    // Game Over Message (centered on top of everything)
    if (m_gameOver) {
        sf::Text gameOverText("GAME OVER", m_font, 48);
        gameOverText.setFillColor(sf::Color::Red);
        gameOverText.setStyle(sf::Text::Bold);

        sf::FloatRect textRect = gameOverText.getLocalBounds();
        gameOverText.setOrigin(textRect.left + textRect.width / 2.0f,
            textRect.top + textRect.height / 2.0f);
        gameOverText.setPosition(m_window.getSize().x / 2.0f,
            m_window.getSize().y / 2.0f);
        m_window.draw(gameOverText);

        sf::Text restartText("Press R to restart", m_font, 24);
        restartText.setFillColor(sf::Color::White);
        textRect = restartText.getLocalBounds();
        restartText.setOrigin(textRect.left + textRect.width / 2.0f,
            textRect.top + textRect.height / 2.0f);
        restartText.setPosition(m_window.getSize().x / 2.0f,
            m_window.getSize().y / 2.0f + 60);
        m_window.draw(restartText);
    }
}

//helper function to give UI elements a clean framed look (panel shape)
void Game::drawUIPanel(float x, float y, float w, float h, sf::Color fill, sf::Color outline) {
    sf::RectangleShape panel(sf::Vector2f(w, h));
    panel.setPosition(x, y);
    panel.setFillColor(fill);
    panel.setOutlineThickness(2.f);
    panel.setOutlineColor(outline);
    m_window.draw(panel);
}

void Game::UIButtons() {
    sf::Vector2f mousePos = m_window.mapPixelToCoords(sf::Mouse::getPosition(m_window));

    // Menu Button
    sf::RectangleShape menuButton(sf::Vector2f(80, 40));
    menuButton.setPosition(GRID_WIDTH * GRID_SIZE + UI_MARGIN, m_window.getSize().y - 100);

    // Check hover state
    bool isMenuHovered = menuButton.getGlobalBounds().contains(mousePos);
    menuButton.setFillColor(isMenuHovered ? sf::Color(150, 150, 250, 200) : sf::Color(100, 100, 200, 200));
    menuButton.setOutlineColor(sf::Color::White);
    menuButton.setOutlineThickness(2.f);
    m_window.draw(menuButton);

    sf::Text menuText("Menu", m_font, 20);
    menuText.setFillColor(isMenuHovered ? sf::Color::Yellow : sf::Color::White);
    menuText.setPosition(menuButton.getPosition().x + 15, menuButton.getPosition().y + 7);
    m_window.draw(menuText);

    m_menuButtonBounds = menuButton.getGlobalBounds();

    // Pause Button
    sf::RectangleShape pauseButton(sf::Vector2f(80, 40));
    pauseButton.setPosition(GRID_WIDTH * GRID_SIZE + UI_MARGIN + 90, m_window.getSize().y - 100);

    bool isPauseHovered = pauseButton.getGlobalBounds().contains(mousePos);
    pauseButton.setFillColor(isPauseHovered ? sf::Color(150, 150, 250, 200) : sf::Color(100, 100, 200, 200));
    pauseButton.setOutlineColor(sf::Color::White);
    pauseButton.setOutlineThickness(2.f);
    m_window.draw(pauseButton);

    sf::Text pauseText("Pause", m_font, 20);
    pauseText.setFillColor(isPauseHovered ? sf::Color::Yellow : sf::Color::White);
    pauseText.setPosition(pauseButton.getPosition().x + 15, pauseButton.getPosition().y + 7);
    m_window.draw(pauseText);

    m_pauseButtonBounds = pauseButton.getGlobalBounds();

    // Restart Button
    sf::RectangleShape restartButton(sf::Vector2f(80, 40));
    restartButton.setPosition(GRID_WIDTH * GRID_SIZE + UI_MARGIN + 180, m_window.getSize().y - 100);

    bool isRestartHovered = restartButton.getGlobalBounds().contains(mousePos);
    restartButton.setFillColor(isRestartHovered ? sf::Color(150, 150, 250, 200) : sf::Color(100, 100, 200, 200));
    restartButton.setOutlineColor(sf::Color::White);
    restartButton.setOutlineThickness(2.f);
    m_window.draw(restartButton);

    sf::Text restartText("Restart", m_font, 20);
    restartText.setFillColor(isRestartHovered ? sf::Color::Yellow : sf::Color::White);
    restartText.setPosition(restartButton.getPosition().x + 5, restartButton.getPosition().y + 7);
    m_window.draw(restartText);

    m_restartButtonBounds = restartButton.getGlobalBounds(); // Add this member variable to your Game class
}