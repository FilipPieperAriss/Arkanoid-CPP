# Arkanoid-CPP

Gra Arkanoid napisana w C++17 z uzyciem biblioteki SFML 3.1.0. Projekt zrealizowany jako pierwszy etap zaliczenia z przedmiotu Informatyka II (Politechnika Gdanska, WEiA, ARiSS).

## Co jest w srodku

Kazda klasa jest w osobnej parze plikow `.h` i `.cpp`. Zrezygnowalem z `using namespace std;` i wyrzucilem cala logike z `main.cpp`, zeby kod byl podzielony na mniejsze moduly.

- `main.cpp` - uruchamia obiekt `Game` i wywoluje `run()`.
- `Game` - glowna petla gry (z `dt`), przelaczanie ekranow (`MainMenu`, `Playing`, `Paused`, `Scores`, `End`) i spinanie reszty klas w calosc.
- `Paddle` i `Ball` - paletka i pilka z walidacja danych wejsciowych oraz ruchem niezaleznym od FPS.
- `Stone` - pojedynczy klocek dziedziczacy po `sf::RectangleShape`. Kolory dla roznych wartosci HP siedza we wspolnej, statycznej tablicy `m_colorLUT` (`std::array`).
- `Level` - trzyma klocki w `std::vector<Stone>`, generuje dwa poziomy i usuwa zbite klocki za pomoca `erase` + `std::remove_if` (zwykla funkcja statyczna zamiast lambdy).
- `CollisionManager` - osobna klasa od wszystkich kolizji (sciany, granice paletki, odbicie pod katem od paletki i zderzenia z klockami).
- `GameState` - zapis i odczyt stanu gry do pliku `zapis.txt`.
- `ScoreManager` - obsluga punktow, zyc i listy Top 5 wynikow w `wyniki.txt` (nie korzysta z SFML).
- `Menu`, `Hud`, `Screen` (klasa bazowa), `MenuScreen`, `ScoresScreen`, `EndScreen` - klasy odpowiedzialne za wyswietlanie ekranow i interfejsu.
- `tests.cpp` - 19 prostych testow jednostkowych i integracyjnych odpalanych w konsoli, bez otwierania okna gry.

## Sterowanie

- `A` / `D` albo strzalki lewo / prawo - ruch paletki
- strzalki gora / dol + `Enter` - wybor opcji w menu
- `P` lub `ESC` - pauza (zapis gry jest tylko w menu pauzy, nie pod klawiszem w trakcie rozgrywki)

## Jak skompilowac i uruchomic (Windows)

Projekt byl kompilowany na:
- MinGW64 GCC (UCRT64) w `C:\mingw64\bin`
- SFML 3.1.0 (wersja pod UCRT64) w `C:\SFML-3.1.0`

Obok pliku `.exe` trzeba wrzucic biblioteki `.dll` z `C:\SFML-3.1.0\bin` oraz `libgcc_s_seh-1.dll`, `libstdc++-6.dll` i `libwinpthread-1.dll` z `C:\mingw64\bin`. Opcjonalnie mozna skopiowac do folderu projektu czcionke `arial.ttf` (jak jej nie ma, gra i tak szuka jej w `C:/Windows/Fonts/arial.ttf`).

Uruchomienie skryptu kompilujacego i gry:
```bat
.\run.bat
