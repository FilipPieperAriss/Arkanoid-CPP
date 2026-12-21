@echo off
C:\mingw64\bin\g++ -std=c++17 -Wall -Wextra -c tests.cpp -I"C:\SFML-3.1.0\include"
C:\mingw64\bin\g++ -std=c++17 -Wall -Wextra -c Paddle.cpp -I"C:\SFML-3.1.0\include"
C:\mingw64\bin\g++ -std=c++17 -Wall -Wextra -c Ball.cpp -I"C:\SFML-3.1.0\include"
C:\mingw64\bin\g++ -std=c++17 -Wall -Wextra -c Stone.cpp -I"C:\SFML-3.1.0\include"
C:\mingw64\bin\g++ -std=c++17 -Wall -Wextra -c CollisionManager.cpp -I"C:\SFML-3.1.0\include"
C:\mingw64\bin\g++ -std=c++17 -Wall -Wextra -c GameState.cpp -I"C:\SFML-3.1.0\include"
C:\mingw64\bin\g++ -std=c++17 -Wall -Wextra -c ScoreManager.cpp -I"C:\SFML-3.1.0\include"
C:\mingw64\bin\g++ tests.o Paddle.o Ball.o Stone.o CollisionManager.o GameState.o ScoreManager.o -o run_tests.exe -L"C:\SFML-3.1.0\lib" -lsfml-graphics -lsfml-window -lsfml-system
run_tests.exe
pause