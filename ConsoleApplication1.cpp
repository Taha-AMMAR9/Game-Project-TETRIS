#include <SFML/Graphics.hpp>
#include <fstream>
#include <iostream>
#include <optional>
#include <string>
using namespace std;

const int ROWS = 20, COLS = 10;
const float CELL = 30.f;
const float BOARD_X = 20.f, BOARD_Y = 20.f;
int board[ROWS][COLS] = { 0 };
int score = 0;
int linesCleared = 0;
int level = 1;
int next_Piece = 0;
char pieces[7][4][4] = { 0 };// added for testing , sample value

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
// Feature 6: Level, speed, and game over values
const int START_SPEED = 30;   // level 1 drops 1 row every 30 frames
const int MAX_SPEED = 5;      // fastest drop limit
const int SPEED_CHANGE = 5;   // 5 frames faster each level
const int START_ROW = 0;
const int START_COL = 3;

int dropSpeed = START_SPEED;
bool gameOver = false;
// feature 6 :Update level every 10 lines and increase drop speed
void updateLevel()
{
    level = (linesCleared / 10) + 1;

    dropSpeed = START_SPEED - (level - 1) * SPEED_CHANGE;
    if (dropSpeed < MAX_SPEED)
    {
        dropSpeed = MAX_SPEED;
    }
}
// Feature 6: Check if a new piece is blocked at the top (row 0, col 3)
void checkGameOver(const char shape[4][4])
{
    for (int r = 0; r < 4; r++)
    {
        for (int c = 0; c < 4; c++)
        {
            if (shape[r][c] == '#')
            {
                int row = START_ROW + r;
                int col = START_COL + c;

                if (row >= 0 && row < ROWS && col >= 0 && col < COLS)
                {
                    if (board[row][col] != 0)
                    {
                        gameOver = true;
                        return;
                    }
                }
            }
        }
    }
}
// Feature 6: Draw score, lines, and level on the right side panel
void drawSidePanel(sf::RenderWindow& window, const sf::Font& font)
{
    const float PANEL_X = 350.f;

    string labels[3] = { "SCORE", "LINES", "LEVEL" };
    int values[3] = { score, linesCleared, level };

    sf::Text text(font);

    for (int i = 0; i < 3; i++)
    {
        float y = 40.f + i * 90.f;

        // Draw SCORE / LINES / LEVEL
        text.setString(labels[i]);
        text.setCharacterSize(18);
        text.setFillColor(sf::Color(180, 190, 210));
        text.setPosition({ PANEL_X, y });
        window.draw(text);

        // Draw number below it
        text.setString(to_string(values[i]));
        text.setCharacterSize(28);
        text.setFillColor(sf::Color::White);
        text.setPosition({ PANEL_X, y + 24.f });
        window.draw(text);
    }
        // Next Option 
        text.setString("NEXT");
        text.setCharacterSize(18);
        text.setFillColor(sf::Color(180, 190, 210));
        text.setPosition({ PANEL_X, 320.f });
        window.draw(text);
      

        sf::RectangleShape block({ CELL - 2, CELL - 2 });
        block.setFillColor(colors[next_Piece + 1]);

        for (int r = 0; r < 4; r++)
        {
            for (int c = 0; c < 4; c++)
            {
                if (pieces[next_Piece][r][c] == '#')
                {
                    block.setPosition({ PANEL_X + c * CELL, 355.f + r * CELL });
                    window.draw(block);
                }
            }
        }
}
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
// Feature 8:Returns true if a valid save existed and loaded, false otherwise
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

// feature 8:Empty savegame.txt when a game ends
void clearSave()
{
    std::ofstream fout("savegame.txt", std::ios::trunc);
    fout.close();
}

int main()
{
    //load font for side panel
    sf::Font font;
    if (!font.openFromFile("arial.ttf"))
    {
        cout << "Error: arial.ttf not found!" << endl;
        return 1;
    }
    sf::RenderWindow window(sf::VideoMode({ 520, 640 }), "Tetris");
    window.setFramerateLimit(60);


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
        drawSidePanel(window, font);
        window.display();
    }
}