# Arkanoid-CPP

Gra Arkanoid w C++17 (SFML 3.1.0) – projekt z przedmiotu Informatyka II (ARiSS, WEiA PG).  
Autor: Filip Pieper

## Struktura projektu

Klasy są podzielone na osobne pary plików `.h` i `.cpp`, bez `using namespace std;` i z krótkim `main.cpp`.

- **Rdzeń:** `main.cpp`, `Game` (pętla gry, stany, obsługa zdarzeń)
- **Logika gry:** `Paddle`, `Ball`, `Stone` (dziedziczy po `sf::RectangleShape`), `Level` (2 poziomy, `std::vector<Stone>`), `CollisionManager`
- **Zapis i wyniki:** `GameState` (`zapis.txt`), `ScoreManager` (punkty, życia, Top 5 w `wyniki.txt`, bez zależności od SFML)
- **Interfejs:** `Screen` (klasa bazowa), `Menu`, `MenuScreen` (menu główne i pauzy), `ScoresScreen`, `EndScreen`, `Hud`
- **Testy:** `tests.cpp` (19 testów uruchamianych w konsoli, bez otwierania okna)

## Sterowanie

- `A` / `D` lub strzałki lewo/prawo – ruch paletki
- Strzałki góra/dół + `Enter` – menu
- `P` lub `ESC` – pauza (zapis gry dostępny z menu pauzy)

## Wymagania

- MinGW64 GCC (UCRT64) w `C:\mingw64\bin`
- SFML 3.1.0 (UCRT64) w `C:\SFML-3.1.0`
- Pliki `.dll` z `SFML\bin` oraz `libgcc_s_seh-1.dll`, `libstdc++-6.dll`, `libwinpthread-1.dll` obok pliku `.exe`
- `arial.ttf` obok pliku `.exe` (opcjonalnie – w razie braku program ładuje ją z `C:/Windows/Fonts/arial.ttf`)

Ścieżki do kompilatora i SFML są wpisane na stałe w `run.bat` i `run_tests.bat`.  
`run_tests.exe` przyjmuje opcjonalny argument z nazwą modułu (`paddle`, `ball`, `stone`, `collisions`, `gamestate`, `score`).
