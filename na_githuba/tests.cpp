#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include "Paddle.h"
#include "Ball.h"
#include "Stone.h"
#include "CollisionManager.h"
#include "GameState.h"
#include "ScoreManager.h"

static bool isDestroyedPredicate(const Stone& stone)
{
    return stone.isDestroyed();
}

static bool almostEqual(float a, float b, float eps = 0.01f)
{
    return std::fabs(a - b) < eps;
}

static int passedTests = 0;
static int failedTests = 0;

static void check(bool condition, const std::string& name)
{
    if (condition)
    {
        std::cout << "[PASS] " << name << "\n";
        passedTests++;
    }
    else
    {
        std::cout << "[FAIL] " << name << "\n";
        failedTests++;
    }
}

int main()
{
    // 1. Test klasy Paddle (ruch + walidacja)
    {
        Paddle p({400.f, 550.f}, {-10.f, 20.f}, 200.f);
        check(p.getSize().x > 0.f, "Paddle: walidacja ujemnej szerokosci");
        p.moveRight(0.5f);
        check(almostEqual(p.getPosition().x, 500.f), "Paddle: ruch w prawo z dt");
        p.moveLeft(0.25f);
        check(almostEqual(p.getPosition().x, 450.f), "Paddle: ruch w lewo z dt");
        check(!p.setPosition({-5.f, 100.f}), "Paddle: odrzucenie ujemnej pozycji");
    }

    // 2. Test klasy Ball (ruch + odbicia)
    {
        Ball b({100.f, 100.f}, {100.f, -200.f}, 10.f);
        b.move(0.5f);
        check(almostEqual(b.getPosition().x, 150.f) && almostEqual(b.getPosition().y, 0.f),
              "Ball: ruch na podstawie dt");
        b.bounceX();
        b.bounceY();
        check(almostEqual(b.getVelocity().x, -100.f) && almostEqual(b.getVelocity().y, 200.f),
              "Ball: odbicie X i Y");
    }

    // 3. Test klasy Stone (HP, niszczenie, usuwanie z wektora)
    {
        std::vector<Stone> stones;
        stones.emplace_back(sf::Vector2f(10.f, 10.f), sf::Vector2f(50.f, 20.f), 2);
        stones.emplace_back(sf::Vector2f(70.f, 10.f), sf::Vector2f(50.f, 20.f), 1);

        check(!stones[0].hit() && stones[0].getHP() == 1, "Stone: trafienie zmniejsza HP");
        check(stones[1].hit() && stones[1].isDestroyed(), "Stone: zniszczenie przy HP=0");

        stones.erase(std::remove_if(stones.begin(), stones.end(), isDestroyedPredicate), stones.end());
        check(stones.size() == 1 && stones[0].getHP() == 1, "Vector<Stone>: erase-remove usuwa zniszczony blok");
    }

    // 4. Test klasy CollisionManager (sciany, paletka, bloki)
    {
        CollisionManager cm(800.f, 600.f);

        Paddle p({20.f, 550.f}, {120.f, 20.f}, 300.f);
        check(cm.clampPaddleToBounds(p) && almostEqual(p.getPosition().x, 60.f),
              "CollisionManager: zatrzymanie paletki na lewej krawedzi");

        Ball wallBall({5.f, 100.f}, {-100.f, 50.f}, 10.f);
        check(cm.resolveBallWalls(wallBall) && wallBall.getVelocity().x > 0.f,
              "CollisionManager: odbicie pilki od lewej sciany");

        Ball fallingBall({400.f, 535.f}, {0.f, 200.f}, 10.f);
        Paddle centerPaddle({400.f, 550.f}, {120.f, 20.f}, 300.f);
        check(cm.resolveBallPaddle(fallingBall, centerPaddle) && fallingBall.getVelocity().y < 0.f,
              "CollisionManager: odbicie pilki od paletki");

        std::vector<Stone> stones;
        stones.emplace_back(sf::Vector2f(200.f, 200.f), sf::Vector2f(100.f, 25.f), 1);
        Ball brickBall({250.f, 230.f}, {0.f, -200.f}, 10.f);
        int pts = cm.resolveBallStones(brickBall, stones);
        check(pts == 30 && stones[0].isDestroyed() && brickBall.getVelocity().y > 0.f,
              "CollisionManager: kolizja pilki z blokiem i punkty");
    }

    // 5. Test serializacji GameState (zapis i odczyt)
    {
        Paddle p({333.f, 550.f}, {120.f, 20.f}, 400.f);
        Ball b({210.f, 300.f}, {150.f, -250.f}, 10.f);
        std::vector<Stone> stones;
        stones.emplace_back(sf::Vector2f(50.f, 60.f), sf::Vector2f(100.f, 25.f), 3);

        GameState saveState;
        saveState.capture(p, b, stones, 120, 2, 2);
        check(saveState.saveToFile("test_zapis.txt"), "GameState: zapis do pliku");

        GameState loadState;
        check(loadState.loadFromFile("test_zapis.txt"), "GameState: odczyt z pliku");
        check(loadState.getScore() == 120 && loadState.getLives() == 2 &&
              loadState.getLevel() == 2 && loadState.getBlocksCount() == 1,
              "GameState: zgodnosc wczytanych danych");
        std::remove("test_zapis.txt");
    }

    // 6. Test ScoreManager (punkty, zycia, tabela wynikow)
    {
        ScoreManager sm("test_wyniki.txt", 2);
        sm.addPoints(150);
        sm.recordCurrentScore();
        check(!sm.loseLife() && sm.getLives() == 1, "ScoreManager: utrata zycia (zostaje 1)");
        check(sm.loseLife() && sm.getLives() == 0, "ScoreManager: utrata ostatniego zycia");
        check(!sm.getHighScores().empty() && sm.getHighScores()[0] == 150,
              "ScoreManager: zapis i sortowanie najlepszych wynikow");
        std::remove("test_wyniki.txt");
    }

    std::cout << "\nPodsumowanie: " << passedTests << " zaliczonych, "
              << failedTests << " niezaliczonych.\n";
    return (failedTests == 0) ? 0 : 1;
}