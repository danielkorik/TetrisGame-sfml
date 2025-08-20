// Menu.cpp
#include "Menu.h"
#include <iostream>

Menu::Menu(sf::RenderWindow& window, sf::Font& font)
    : m_window(window), m_font(font), m_selectedIndex(0), m_hoverIndex(-1) {

    // Load background texture
    if (!m_backgroundTexture.loadFromFile("menuBg.jpg")) {
        std::cerr << "Failed to load background image!" << std::endl;
    }
    m_backgroundSprite.setTexture(m_backgroundTexture);
    m_backgroundSprite.setScale(
        float(m_window.getSize().x) / m_backgroundTexture.getSize().x,
        float(m_window.getSize().y) / m_backgroundTexture.getSize().y
    );
    ////// Load and play background music
    if (!m_menuMusic.openFromFile("menuMusic.ogg")) {
        std::cerr << "Failed to load menu music!" << std::endl;
    }
    else {
        m_menuMusic.setLoop(true);
        m_menuMusic.setVolume(50); // Adjust volume as needed
        m_menuMusic.play();
    }

    createMainMenu();
    createSettings();
    createInstructions();
}

void Menu::createMainMenu() {
    m_menuItems.clear();

    std::vector<std::string> options = { "Play", "Settings", "Instructions", "Exit" };

    for (int i = 0; i < options.size(); i++) {
        sf::Text text;
        text.setFont(m_font);
        text.setString(options[i]);
        text.setCharacterSize(36);
        text.setFillColor(i == 0 ? sf::Color::Blue : sf::Color::White);

        // Center text
        sf::FloatRect bounds = text.getLocalBounds();
        text.setOrigin(bounds.left + bounds.width / 2.0f - 50, bounds.top + bounds.height / 2.0f);
        text.setPosition(
            m_window.getSize().x / 2.0f,
            m_window.getSize().y / 2.0f + i * 60 - 100
        );

        m_menuItems.push_back(text);
    }

    // Add title
    sf::Text title;
    title.setFont(m_font);
    title.setString("MODERN TETRIS");
    title.setCharacterSize(38);
    title.setFillColor(sf::Color::Magenta);
    title.setStyle(sf::Text::Bold);

    sf::FloatRect bounds = title.getLocalBounds();
    title.setOrigin(bounds.left + bounds.width / 2.0f, bounds.top + bounds.height / 2.0f);
    title.setPosition(m_window.getSize().x / 2.0f + 50, m_window.getSize().y / 8.0f);
    m_menuItems.push_back(title);

    // Signature text
    m_signatureText.setFont(m_font);
    m_signatureText.setString("Made by DanielKorik");
    m_signatureText.setCharacterSize(18);
    m_signatureText.setFillColor(sf::Color(200, 200, 200)); // Light gray

    sf::FloatRect sigBounds = m_signatureText.getLocalBounds();
    m_signatureText.setOrigin(sigBounds.left + sigBounds.width, sigBounds.top + sigBounds.height);
    m_signatureText.setPosition(
        m_window.getSize().x - 20.f, // Padding from right
        m_window.getSize().y - 10.f  // Padding from bottom
    );
}

void Menu::createSettings() {
    m_settingsItems.clear();

    // Title
    sf::Text title;
    title.setFont(m_font);
    title.setString("SETTINGS");
    title.setCharacterSize(48);
    title.setFillColor(sf::Color::Yellow);
    title.setStyle(sf::Text::Bold);

    sf::FloatRect bounds = title.getLocalBounds();
    title.setOrigin(bounds.left + bounds.width / 2.0f, bounds.top + bounds.height / 2.0f);
    title.setPosition(m_window.getSize().x / 2.0f, m_window.getSize().y / 4.0f);
    m_settingsItems.push_back(title);

    // Settings options
    std::vector<std::string> options = {
        "Ghost Piece: ON",
        "Starting Level: 1",
        "Back to Menu"
    };

    for (int i = 0; i < options.size(); i++) {
        sf::Text text;
        text.setFont(m_font);
        text.setString(options[i]);
        text.setCharacterSize(36);
        text.setFillColor(sf::Color::White);

        bounds = text.getLocalBounds();
        text.setOrigin(bounds.left + bounds.width / 2.0f - 50, bounds.top + bounds.height / 2.0f);
        text.setPosition(
            m_window.getSize().x / 2.0f,
            m_window.getSize().y / 2.0f + i * 60 - 50
        );

        m_settingsItems.push_back(text);
    }
}

void Menu::createInstructions() {
    m_instructionsText.clear();

    // Title
    sf::Text title;
    title.setFont(m_font);
    title.setString("HOW TO PLAY");
    title.setCharacterSize(48);
    title.setFillColor(sf::Color::Cyan);
    title.setStyle(sf::Text::Bold);

    sf::FloatRect bounds = title.getLocalBounds();
    title.setOrigin(bounds.left + bounds.width / 2.0f, bounds.top + bounds.height / 2.0f);
    title.setPosition(m_window.getSize().x / 2.0f + 90, m_window.getSize().y / 6.0f);
    m_instructionsText.push_back(title);

    // Instructions text
    std::vector<std::string> lines = {
        "Tetris Controls:",
        "Left/Right Arrow: Move piece",
        "Up Arrow: Rotate clockwise",
        "Z Key: Rotate counter-clockwise",
        "Down Arrow: Soft drop",
        "Space: Hard drop (instant)",
        "P Key: Pause game",
        "",
        "Objective:",
        "Clear lines by filling horizontal",
        "rows with blocks. Each line cleared",
        "gives you points and increases",
        "your level, making the game faster.",
        "",
        "Press ESC to return to menu"
    };

    for (int i = 0; i < lines.size(); i++) {
        sf::Text text;
        text.setFont(m_font);
        text.setString(lines[i]);
        text.setCharacterSize(24);
        text.setFillColor(sf::Color::White);

        if (i == 0) { // "Tetris Controls" header
            text.setFillColor(sf::Color::Green);
            text.setCharacterSize(28);
        }

        text.setPosition(
            m_window.getSize().x / 2.0f - 90,
            m_window.getSize().y / 4.0f + i * 30
        );

        m_instructionsText.push_back(text);
    }


}

void Menu::draw() {
    //Draw the backgorund picture

    m_window.draw(m_backgroundSprite);

    switch (m_currentScreen) {
    case Screen::MainMenu:
        for (auto& item : m_menuItems) {
            m_window.draw(item);
        }
        m_window.draw(m_signatureText); // Signature

        break;

    case Screen::Settings:
        for (auto& item : m_settingsItems) {
            m_window.draw(item);
        }
        break;

    case Screen::Instructions:
        for (auto& item : m_instructionsText) {
            m_window.draw(item);
        }
        break;
    }

}

void Menu::handleInput(const sf::Event& event) {
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
        if (m_currentScreen != Screen::MainMenu) {
            m_currentScreen = Screen::MainMenu;
            m_selectedIndex = 0;
            m_hoverIndex = -1;
        }
        return;
    }

    if (m_currentScreen == Screen::MainMenu) {
        handleMainMenuInput(event);
    }
    else if (m_currentScreen == Screen::Settings) {
        handleSettingsInput(event);
    }
    else if (m_currentScreen == Screen::Instructions) {
        handleInstructionsInput(event);
    }
}

void Menu::handleMainMenuInput(const sf::Event& event) {
    if (event.type == sf::Event::MouseMoved) {
        sf::Vector2f mousePos = m_window.mapPixelToCoords(sf::Mouse::getPosition(m_window));
        m_hoverIndex = -1;

        // Skip title (last item)
        for (size_t i = 0; i < m_menuItems.size() - 1; ++i) {
            if (m_menuItems[i].getGlobalBounds().contains(mousePos)) {
                m_hoverIndex = static_cast<int>(i);
                break;
            }
        }

        updateVisuals();
    }

    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
        if (m_hoverIndex != -1) {
            m_selectedIndex = m_hoverIndex;
            updateVisuals();

            switch (m_selectedIndex) {
            case 0: // Play
                m_startGame = true;
                m_playClicked = true;
                m_menuMusic.stop();
                break;
            case 1: // Settings
                m_currentScreen = Screen::Settings;
                m_selectedIndex = 0;
                break;
            case 2: // Instructions
                m_currentScreen = Screen::Instructions;
                break;
            case 3: // Exit
                m_window.close();
                break;
            }
        }
    }

    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Up) {
            m_selectedIndex = (m_selectedIndex - 1) % (m_menuItems.size() - 1);
            updateVisuals();
        }
        else if (event.key.code == sf::Keyboard::Down) {
            m_selectedIndex = (m_selectedIndex + 1) % (m_menuItems.size() - 1);
            updateVisuals();
        }
        else if (event.key.code == sf::Keyboard::Enter) {
            switch (m_selectedIndex) {
            case 0: // Play
                m_startGame = true;
                break;
            case 1: // Settings
                m_currentScreen = Screen::Settings;
                m_selectedIndex = 0;
                break;
            case 2: // Instructions
                m_currentScreen = Screen::Instructions;
                break;
            case 3: // Exit
                m_window.close();
                break;
            }
        }
    }
}

void Menu::handleSettingsInput(const sf::Event& event) {
    if (event.type == sf::Event::MouseMoved) {
        sf::Vector2f mousePos = m_window.mapPixelToCoords(sf::Mouse::getPosition(m_window));
        m_hoverIndex = -1;

        // Skip title (first item)
        for (size_t i = 1; i < m_settingsItems.size(); ++i) {
            if (m_settingsItems[i].getGlobalBounds().contains(mousePos)) {
                m_hoverIndex = static_cast<int>(i - 1);
                break;
            }
        }

        updateVisuals();
    }

    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
        if (m_hoverIndex != -1) {
            m_selectedIndex = m_hoverIndex;
            updateVisuals();

            switch (m_selectedIndex) {
            case 0: // Toggle ghost piece
                m_ghostPieceEnabled = !m_ghostPieceEnabled;
                m_settingsItems[1].setString("Ghost Piece: " + std::string(m_ghostPieceEnabled ? "ON" : "OFF"));
                break;
            case 1: // Change starting level
                m_startLevel = (m_startLevel % 10) + 1; // Cycle 1-10
                m_settingsItems[2].setString("Starting Level: " + std::to_string(m_startLevel));
                break;
            case 2: // Back to menu
                m_currentScreen = Screen::MainMenu;
                m_selectedIndex = 1; // Highlight Settings button
                break;
            }
        }
    }

    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Up) {
            m_selectedIndex = (m_selectedIndex + m_settingsItems.size() - 2) % (m_settingsItems.size() - 1);
            updateVisuals();
        }
        else if (event.key.code == sf::Keyboard::Down) {
            m_selectedIndex = (m_selectedIndex + 1) % (m_settingsItems.size() - 1);
            updateVisuals();
        }
        else if (event.key.code == sf::Keyboard::Enter || event.key.code == sf::Keyboard::Right) {
            switch (m_selectedIndex) {
            case 0: // Toggle ghost piece
                m_ghostPieceEnabled = !m_ghostPieceEnabled;
                m_settingsItems[1].setString("Ghost Piece: " + std::string(m_ghostPieceEnabled ? "ON" : "OFF"));
                break;
            case 1: // Change starting level
                m_startLevel = (m_startLevel % 10) + 1; // Cycle 1-10
                m_settingsItems[2].setString("Starting Level: " + std::to_string(m_startLevel));
                break;
            case 2: // Back to menu
                m_currentScreen = Screen::MainMenu;
                m_selectedIndex = 1; // Highlight Settings button
                break;
            }
        }
        else if (event.key.code == sf::Keyboard::Left) {
            if (m_selectedIndex == 0) {
                m_ghostPieceEnabled = !m_ghostPieceEnabled;
                m_settingsItems[1].setString("Ghost Piece: " + std::string(m_ghostPieceEnabled ? "ON" : "OFF"));
            }
            else if (m_selectedIndex == 1) {
                m_startLevel = (m_startLevel - 2 + 10) % 10 + 1; // Cycle 1-10 backwards
                m_settingsItems[2].setString("Starting Level: " + std::to_string(m_startLevel));
            }
        }
    }
}

void Menu::handleInstructionsInput(const sf::Event& event) {
    if (event.type == sf::Event::MouseMoved) {
        sf::Vector2f mousePos = m_window.mapPixelToCoords(sf::Mouse::getPosition(m_window));
        m_hoverIndex = -1;

        // Check only the back button (last item)
        if (m_instructionsText.back().getGlobalBounds().contains(mousePos)) {
            m_hoverIndex = 0;
        }

        updateVisuals();
    }

    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
        if (m_hoverIndex == 0) {
            m_currentScreen = Screen::MainMenu;
        }
    }

    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter) {
        m_currentScreen = Screen::MainMenu;
    }
}

void Menu::updateVisuals() {
    // Main menu highlighting
    if (m_currentScreen == Screen::MainMenu) {
        for (size_t i = 0; i < m_menuItems.size() - 1; ++i) { // Skip title
            if (static_cast<int>(i) == m_hoverIndex)
                m_menuItems[i].setFillColor(sf::Color::Yellow);
            else if (static_cast<int>(i) == m_selectedIndex)
                m_menuItems[i].setFillColor(sf::Color::Cyan);
            else
                m_menuItems[i].setFillColor(sf::Color::White);
        }
    }
    // Settings highlighting
    else if (m_currentScreen == Screen::Settings) {
        for (size_t i = 1; i < m_settingsItems.size(); ++i) { // Skip title
            if (static_cast<int>(i - 1) == m_hoverIndex)
                m_settingsItems[i].setFillColor(sf::Color::Yellow);
            else if (static_cast<int>(i - 1) == m_selectedIndex)
                m_settingsItems[i].setFillColor(sf::Color::Cyan);
            else
                m_settingsItems[i].setFillColor(sf::Color::White);
        }
    }
    // Instructions highlighting (only back button)
    else if (m_currentScreen == Screen::Instructions) {
        if (m_hoverIndex == 0)
            m_instructionsText.back().setFillColor(sf::Color::Yellow);
        else
            m_instructionsText.back().setFillColor(sf::Color::Green);
    }
}