@echo off
C:\mingw64\bin\g++ -std=c++17 -Wall -Wextra -c main.cpp -I"C:\SFML-3.1.0\include"
C:\mingw64\bin\g++ -std=c++17 -Wall -Wextra -c Game.cpp -I"C:\SFML-3.1.0\include"
C:\mingw64\bin\g++ -std=c++17 -Wall -Wextra -c Paddle.cpp -I"C:\SFML-3.1.0\include"
C:\mingw64\bin\g++ -std=c++17 -Wall -Wextra -c Ball.cpp -I"C:\SFML-3.1.0\include"
C:\mingw64\bin\g++ -std=c++17 -Wall -Wextra -c Stone.cpp -I"C:\SFML-3.1.0\include"
C:\mingw64\bin\g++ -std=c++17 -Wall -Wextra -c Level.cpp -I"C:\SFML-3.1.0\include"
C:\mingw64\bin\g++ -std=c++17 -Wall -Wextra -c CollisionManager.cpp -I"C:\SFML-3.1.0\include"
C:\mingw64\bin\g++ -std=c++17 -Wall -Wextra -c GameState.cpp -I"C:\SFML-3.1.0\include"
C:\mingw64\bin\g++ -std=c++17 -Wall -Wextra -c ScoreManager.cpp -I"C:\SFML-3.1.0\include"
C:\mingw64\bin\g++ -std=c++17 -Wall -Wextra -c Menu.cpp -I"C:\SFML-3.1.0\include"
C:\mingw64\bin\g++ -std=c++17 -Wall -Wextra -c Screen.cpp -I"C:\SFML-3.1.0\include"
C:\mingw64\bin\g++ -std=c++17 -Wall -Wextra -c MenuScreen.cpp -I"C:\SFML-3.1.0\include"
C:\mingw64\bin\g++ -std=c++17 -Wall -Wextra -c ScoresScreen.cpp -I"C:\SFML-3.1.0\include"
C:\mingw64\bin\g++ -std=c++17 -Wall -Wextra -c EndScreen.cpp -I"C:\SFML-3.1.0\include"
C:\mingw64\bin\g++ -std=c++17 -Wall -Wextra -c Hud.cpp -I"C:\SFML-3.1.0\include"
C:\mingw64\bin\g++ main.o Game.o Paddle.o Ball.o Stone.o Level.o CollisionManager.o GameState.o ScoreManager.o Menu.o Screen.o MenuScreen.o ScoresScreen.o EndScreen.o Hud.o -o arkanoid.exe -L"C:\SFML-3.1.0\lib" -lsfml-graphics -lsfml-window -lsfml-system
if errorlevel 1 (
    echo BLAD KOMPILACJI! Sprawdz komunikaty powyzej.
    pause
    exit /b 1
)
echo Kompilacja zakonczona sukcesem! Uruchamianie...
arkanoid.exe