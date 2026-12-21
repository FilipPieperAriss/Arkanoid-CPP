#include "Game.h"
#include "GameState.h"

sf::Font Game::loadFont()
{
    sf::Font font;
    if (!font.openFromFile("arial.ttf"))
    {
        if (!font.openFromFile("C:/Windows/Fonts/arial.ttf")) {}
    }
    return font;
}

Game::Game()
    : m_window(sf::VideoMode({WINDOW_WIDTH, WINDOW_HEIGHT}), "Arkanoid"),
      m_font(loadFont()),
      m_state(AppState::MainMenu),
      m_mainMenuScreen(m_font, "ARKANOID",
                       {"Nowa gra", "Wczytaj gre", "Ostatnie wyniki", "Wyjscie"},
                       "Sterowanie: A/D lub Strzalki | Pauza/Zapis: P lub ESC",
                       static_cast<float>(WINDOW_WIDTH), static_cast<float>(WINDOW_HEIGHT), false),
      m_pauseScreen(m_font, "PAUZA",
                    {"Wznow gre", "Zapisz gre", "Powrot do menu"},
                    "", static_cast<float>(WINDOW_WIDTH), static_cast<float>(WINDOW_HEIGHT), true),
      m_scoresScreen(m_font, static_cast<float>(WINDOW_WIDTH)),
      m_endScreen(m_font, static_cast<float>(WINDOW_WIDTH)),
      m_hud(m_font),
      m_paddle({400.f, 550.f}, {120.f, 20.f}, 460.f),
      m_ball({400.f, 480.f}, {220.f, -260.f}, 10.f),
      m_level(static_cast<float>(WINDOW_WIDTH), 2),
      m_collisions(static_cast<float>(WINDOW_WIDTH), static_cast<float>(WINDOW_HEIGHT)),
      m_scoreManager("wyniki.txt", 3)
{
    m_window.setFramerateLimit(60);
    m_window.setKeyRepeatEnabled(false);
}

void Game::run()
{
    while (m_window.isOpen())
    {
        float dt = m_deltaClock.restart().asSeconds();
        if (dt > 0.05f) { dt = 0.05f; }

        processEvents();
        if (m_state == AppState::Playing)
        {
            handleGameplayInput(dt);
            update(dt);
        }
        render();
    }
}

void Game::processEvents()
{
    while (const std::optional event = m_window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
        {
            m_window.close();
        }
        else if (const auto* key = event->getIf<sf::Event::KeyPressed>())
        {
            handleKey(key->scancode);
        }
    }
}

void Game::handleKey(sf::Keyboard::Scancode key)
{
    if (m_state == AppState::MainMenu) { handleMainMenu(key); }
    else if (m_state == AppState::Paused) { handlePause(key); }
    else if (m_state == AppState::Playing && (key == sf::Keyboard::Scancode::P || key == sf::Keyboard::Scancode::Escape))
    {
        m_pauseScreen.resetSelection();
        m_pauseScreen.setStatusMessage("");
        m_state = AppState::Paused;
    }
    else if (m_state == AppState::Scores && (key == sf::Keyboard::Scancode::Escape || key == sf::Keyboard::Scancode::Enter))
    {
        m_state = AppState::MainMenu;
    }
    else if (m_state == AppState::End)
    {
        if (key == sf::Keyboard::Scancode::Enter) { startNewGame(); }
        else if (key == sf::Keyboard::Scancode::Escape)
        {
            m_mainMenuScreen.setStatusMessage("");
            m_state = AppState::MainMenu;
        }
    }
}

void Game::handleMainMenu(sf::Keyboard::Scancode key)
{
    int choice = m_mainMenuScreen.handleKey(key);
    if (choice == 0) { startNewGame(); }
    else if (choice == 1)
    {
        m_mainMenuScreen.setStatusMessage(loadGame() ? "" : "Brak poprawnego pliku zapis.txt");
    }
    else if (choice == 2)
    {
        m_scoreManager.loadHighScores();
        m_scoresScreen.setScores(m_scoreManager.getHighScores());
        m_state = AppState::Scores;
    }
    else if (choice == 3) { m_window.close(); }
}

void Game::handlePause(sf::Keyboard::Scancode key)
{
    if (key == sf::Keyboard::Scancode::Escape || key == sf::Keyboard::Scancode::P)
    {
        m_state = AppState::Playing;
        return;
    }
    int choice = m_pauseScreen.handleKey(key);
    if (choice == 0) { m_state = AppState::Playing; }
    else if (choice == 1)
    {
        m_pauseScreen.setStatusMessage(saveGame() ? "Stan gry zapisano do zapis.txt!" : "Blad zapisu pliku!");
    }
    else if (choice == 2)
    {
        m_mainMenuScreen.resetSelection();
        m_state = AppState::MainMenu;
    }
}

void Game::handleGameplayInput(float dt)
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) { m_paddle.moveLeft(dt); }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) { m_paddle.moveRight(dt); }
    m_collisions.clampPaddleToBounds(m_paddle);
}

void Game::update(float dt)
{
    m_ball.move(dt);
    m_collisions.resolveBallWalls(m_ball);
    m_collisions.resolveBallPaddle(m_ball, m_paddle);
    m_scoreManager.addPoints(m_level.resolveCollision(m_ball, m_collisions));

    if (m_collisions.isBallBelowBottom(m_ball))
    {
        if (m_scoreManager.loseLife()) { finishGame(false); return; }
        resetRound();
    }
    else if (m_level.isCleared())
    {
        if (m_level.hasNextLevel()) { m_level.load(m_level.getCurrentLevel() + 1); resetRound(); }
        else { finishGame(true); }
    }
    m_hud.update(m_scoreManager.getScore(), m_scoreManager.getLives(), m_level.getCurrentLevel(), m_level.getMaxLevels());
}

void Game::render()
{
    m_window.clear(sf::Color(20, 25, 35));
    if (m_state == AppState::MainMenu) { m_mainMenuScreen.draw(m_window); }
    else if (m_state == AppState::Scores) { m_scoresScreen.draw(m_window); }
    else if (m_state == AppState::End) { m_endScreen.draw(m_window); }
    else
    {
        m_paddle.draw(m_window);
        m_ball.draw(m_window);
        m_level.draw(m_window);
        m_hud.draw(m_window);
        if (m_state == AppState::Paused) { m_pauseScreen.draw(m_window); }
    }
    m_window.display();
}

void Game::startNewGame()
{
    m_scoreManager.reset(3);
    m_mainMenuScreen.setStatusMessage("");
    m_level.load(1);
    resetRound();
    m_hud.update(0, 3, 1, m_level.getMaxLevels());
    m_state = AppState::Playing;
}

void Game::resetRound()
{
    m_paddle.setPosition({static_cast<float>(WINDOW_WIDTH) / 2.f, 550.f});
    float factor = (m_level.getCurrentLevel() == 1) ? 1.f : 1.15f;
    m_ball.reset({static_cast<float>(WINDOW_WIDTH) / 2.f, 470.f}, {220.f * factor, -260.f * factor});
}

void Game::finishGame(bool victory)
{
    m_scoreManager.recordCurrentScore();
    m_endScreen.configure(victory, m_scoreManager.getScore());
    m_state = AppState::End;
}

bool Game::saveGame()
{
    GameState state;
    state.capture(m_paddle, m_ball, m_level.getStones(), m_scoreManager.getScore(), m_scoreManager.getLives(), m_level.getCurrentLevel());
    return state.saveToFile("zapis.txt");
}

bool Game::loadGame()
{
    GameState state;
    if (!state.loadFromFile("zapis.txt")) { return false; }
    int score = 0, lives = 3, level = 1;
    state.apply(m_paddle, m_ball, m_level.getStones(), m_level.getBlockSize(), score, lives, level);
    m_scoreManager.setScore(score);
    m_scoreManager.setLives(lives);
    m_level.setCurrentLevel(level);
    m_hud.update(score, lives, m_level.getCurrentLevel(), m_level.getMaxLevels());
    m_state = AppState::Playing;
    return true;
}