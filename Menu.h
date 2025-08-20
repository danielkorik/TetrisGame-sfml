// Menu.h
#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include<SFML/Audio.hpp>

class Menu {
public:
    enum class Screen { MainMenu, Settings, Instructions };

    Menu(sf::RenderWindow& window, sf::Font& font);

    void draw();
    void handleInput(const sf::Event& event);

    Screen getCurrentScreen() const { return m_currentScreen; }
    bool shouldStartGame() const { return m_startGame; }
    void reset() { m_currentScreen = Screen::MainMenu; m_startGame = false; }

    // Mouse click detection
    bool wasPlayClicked() const { return m_playClicked; }
    void clearPlayClick() { m_playClicked = false; }
    void handleMainMenuInput(const sf::Event& event);
    void handleSettingsInput(const sf::Event& event);
    void handleInstructionsInput(const sf::Event& event);
    int getStartLevel() const { return m_startLevel; }
    bool isGhostPieceEnabled() const { return m_ghostPieceEnabled; }
private:
    void updateVisuals();
    void createMainMenu();
    void createSettings();
    void createInstructions();

    sf::RenderWindow& m_window;
    sf::Font& m_font;
    sf::Texture m_backgroundTexture;
    sf::Sprite m_backgroundSprite;
    sf::Music m_menuMusic;


    std::vector<sf::Text> m_menuItems;
    std::vector<sf::Text> m_settingsItems;
    std::vector<sf::Text> m_instructionsText;
    sf::Text m_signatureText;

    Screen m_currentScreen = Screen::MainMenu;
    int m_selectedIndex = 0;
    int m_hoverIndex = -1;

    bool m_startGame = false;
    bool m_playClicked = false;

    // Settings variables
    bool m_ghostPieceEnabled = true;
    int m_startLevel = 1;
};