#include <SFML/Graphics.hpp>
#include <fstream>
#include <iostream>
#include <optional>
using namespace std;

enum Key { NONE, LEFT, RIGHT, DOWN, ROTATE, DROP };

//feature 8 game savegame.txt
void saveGame()
{
    std::ofstream fout("savegame.txt");
    if (!fout)
        return;

    // Line 1: Score, lines cleared, and current level
    fout << score << " " << linesCleared << " " << level << "\n";
    // Line 2: Next piece index (0 to 6)
    fout << next_Piece << "\n";

    // Lines 3 to 22: The 20x10 board grid
    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            fout << board[r][c] << (c < COLS - 1 ? " " : "");
        }
        fout << "\n";
    }
    fout.close();
}
// Returns true if a valid save existed and loaded, false otherwise
bool loadGame()
{
    std::ifstream fin("savegame.txt");
    if (!fin)
        return false;

    // Checking , file is empty or not
    if (!(fin >> score >> linesCleared >> level))
        return false;

    if (!(fin >> next_Piece))
        return false;

    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            if (!(fin >> board[r][c]))
                return false;
        }
    }
    fin.close();
    return true;
}

// Empty savegame.txt when a game ends
void clearSave()
{
    std::ofstream fout("savegame.txt", std::ios::trunc);
    fout.close();
}

int main()
{
    sf::RenderWindow window(sf::VideoMode({ 520, 640 }), "Tetris");
    window.setFramerateLimit(60);

    const int ROWS = 20, COLS = 10;
    const float CELL = 30.f;
    const float BOARD_X = 20.f, BOARD_Y = 20.f;

    sf::Color colors[8] = {
        sf::Color(25, 25, 45),   // 0: empty
        sf::Color::Cyan,         // 1: I
        sf::Color::Yellow,       // 2: O
        sf::Color(170, 90, 255), // 3: T
        sf::Color::Green,        // 4: S
        sf::Color::Red,          // 5: Z
        sf::Color::Blue,         // 6: J
        sf::Color(255, 150, 0)   // 7: L
    };

    int board[ROWS][COLS] = {};  // all cells empty

    sf::RectangleShape block({ CELL - 2, CELL - 2 });

    int testRow = 0, testCol = 4;  // temporary test block

    while (window.isOpen())
    {
        Key pressedKey = NONE;

        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
            else if (const auto* key = event->getIf<sf::Event::KeyPressed>())
            {
                if (key->code == sf::Keyboard::Key::Left)
                    pressedKey = LEFT;
                else if (key->code == sf::Keyboard::Key::Right)
                    pressedKey = RIGHT;
                else if (key->code == sf::Keyboard::Key::Down)
                    pressedKey = DOWN;
                else if (key->code == sf::Keyboard::Key::Up)
                    pressedKey = ROTATE;
                else if (key->code == sf::Keyboard::Key::Space)
                    pressedKey = DROP;
                else if (key->code == sf::Keyboard::Key::Escape)
                    window.close();
            }
        }

        // Update (just moves a test block for now)
        if (pressedKey == LEFT && testCol > 0) testCol--;
        if (pressedKey == RIGHT && testCol < COLS - 1) testCol++;
        if (pressedKey == DOWN && testRow < ROWS - 1) testRow++;

        // Draw
        window.clear(sf::Color::Black);
        for (int r = 0; r < ROWS; r++)
        {
            for (int c = 0; c < COLS; c++)
            {
                int value = board[r][c];
                if (r == testRow && c == testCol) value = 3;  // test block

                block.setFillColor(colors[value]);
                block.setPosition({ BOARD_X + c * CELL + 1, BOARD_Y + r * CELL + 1 });
                window.draw(block);
            }
        }
        window.display();
    }
}