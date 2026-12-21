#ifndef GAME_H
#define GAME_H

#include <SFML/Graphics.hpp>
#include "Paddle.h"
#include "Ball.h"
#include "Level.h"
#include "CollisionManager.h"
#include "ScoreManager.h"
#include "MenuScreen.h"
#include "ScoresScreen.h"
#include "EndScreen.h"
#include "Hud.h"

class Game
{
private:
    enum class AppState { MainMenu, Playing, Paused, Scores, End };

    static constexpr unsigned int WINDOW_WIDTH = 800;
    static constexpr unsigned int WINDOW_HEIGHT = 600;

    sf::RenderWindow m_window;
    sf::Clock m_deltaClock;
    sf::Font m_font;
    AppState m_state;

    MenuScreen m_mainMenuScreen;
    MenuScreen m_pauseScreen;
    ScoresScreen m_scoresScreen;
    EndScreen m_endScreen;
    Hud m_hud;

    Paddle m_paddle;
    Ball m_ball;
    Level m_level;
    CollisionManager m_collisions;
    ScoreManager m_scoreManager;

    static sf::Font loadFont();

    void processEvents();
    void handleKey(sf::Keyboard::Scancode key);
    void handleMainMenu(sf::Keyboard::Scancode key);
    void handlePause(sf::Keyboard::Scancode key);
    void handleGameplayInput(float dt);

    void update(float dt);
    void render();

    void startNewGame();
    void resetRound();
    void finishGame(bool victory);
    bool saveGame();
    bool loadGame();

public:
    Game();
    void run();
};

#endif