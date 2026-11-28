#include <SFML/Graphics.hpp>
#include <fstream>
#include <iostream>
#include <optional>
#include <string>
using namespace std;

const int ROWS = 20, COLS = 10;
const float CELL = 30.f;
const float BOARD_X = 20.f, BOARD_Y = 20.f;
const float PANEL_X = 350.f;
const float PANEL_X = 350.f;

int board[ROWS][COLS] = { 0 };
int score = 0;
int linesCleared = 0;
int level = 1;
int next_Piece = 0;
char pieces[7][4][4] = { 0 };

sf::Color colors[8] = {
    sf::Color(25, 25, 45),
    sf::Color(0, 240, 240),
    sf::Color(240, 240, 0),
    sf::Color(160, 0, 240),
    sf::Color(0, 240, 0),
    sf::Color(240, 0, 0),
    sf::Color(0, 0, 240),
    sf::Color(240, 160, 0)
};

// Feature 6: Level, speed, and game over values
const int START_SPEED = 30;   // level 1 drops 1 row every 30 frames
const int MAX_SPEED = 5;      // fastest drop limit
const int SPEED_CHANGE = 5;   // 5 frames faster each level
const int START_ROW = 0;
const int START_COL = 3;

bool loadPieces()
int dropSpeed = START_SPEED;
bool gameOver = false;

bool loadPieces()
{
    ifstream fin("pieces.txt");
    if (!fin)
        return false;

    int count;
    if (!(fin >> count))
        return false;

    for (int p = 0; p < 7; p++)
    {
        for (int r = 0; r < 4; r++)
        {
            for (int c = 0; c < 4; c++)
            {
                char ch;
                if (!(fin >> ch))
                    return false;
                pieces[p][r][c] = ch;
            }
        }
    }
    fin.close();
    return true;
}

// Feature 6: Update level every 10 lines and increase drop speed
void updateLevel()
{
    ifstream fin("pieces.txt");
    if (!fin)
        return false;

    int count;
    if (!(fin >> count))
        return false;

    for (int p = 0; p < 7; p++)
    level = (linesCleared / 10) + 1;
    dropSpeed = START_SPEED - (level - 1) * SPEED_CHANGE;
    if (dropSpeed < MAX_SPEED)
    {
        for (int r = 0; r < 4; r++)
        {
            for (int c = 0; c < 4; c++)
            {
                char ch;
                if (!(fin >> ch))
                    return false;
                pieces[p][r][c] = ch;
            }
        }
    }
    fin.close();
    return true;
}

void drawSidePanel(sf::RenderWindow& window, sf::Font& font)

// Helper function to draw text on screen
void drawText(sf::RenderWindow& window, const sf::Font& font, const string& str, int size, sf::Color color, float x, float y)
{
    sf::Text text(font);
    text.setString(str);
    text.setCharacterSize(size);
    text.setFillColor(color);
    text.setPosition({ x, y });
    window.draw(text);
}

// Feature 6: Draw score, lines, level, and next piece on the right side panel
void drawSidePanel(sf::RenderWindow& window, const sf::Font& font)
{
    string labels[3] = { "SCORE", "LINES", "LEVEL" };
    int values[3] = { score, linesCleared, level };

    for (int i = 0; i < 3; i++)
    {
        float y = 40.f + i * 80.f;
        float y = 40.f + i * 90.f;
        drawText(window, font, labels[i], 18, sf::Color(180, 190, 210), PANEL_X, y);
        drawText(window, font, to_string(values[i]), 28, sf::Color::White, PANEL_X, y + 24.f);
    }

    drawText(window, font, "NEXT", 18, sf::Color(180, 190, 210), PANEL_X, 320.f);

        text.setString(labels[i]);
        text.setCharacterSize(18);
        text.setFillColor(sf::Color(180, 190, 210));
        text.setPosition({ PANEL_X, y });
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
        text.setString(to_string(values[i]));
        text.setCharacterSize(24);
        text.setFillColor(sf::Color::White);
        text.setPosition({ PANEL_X, y + 24.f });
        window.draw(text);
    }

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

void saveGame()
{
    std::ofstream fout("savegame.txt");
    if (!fout)
        return;
    // Line 1: Score, lines cleared, and current level
    fout << score << " " << linesCleared << " " << level << "\n";
    // Line 2: Next piece index (0 to 6)
    fout << next_Piece << endl;
    // Lines 3 to 22: 20x10 board 
    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            fout << board[r][c] << (c < COLS - 1 ? " " : "");
        }
        fout << endl;

    }
    fout.close();
}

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
    if (!loadPieces())
    {
        cout << "Error: pieces.txt not found or invalid!" << endl;
        return 1;
    }

    sf::Font font;
    if (!font.openFromFile("arial.ttf"))
    {
        cout << "Error: arial.ttf not found!" << endl;
        return 1;
    }
    sf::RenderWindow window(sf::VideoMode({ 520, 640 }), "Tetris");
    window.setFramerateLimit(60);

    sf::RectangleShape block({ CELL - 2, CELL - 2 });

    int testRow = 0, testCol = 4;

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

        if (pressedKey == LEFT && testCol > 0) testCol--;
        if (pressedKey == RIGHT && testCol < COLS - 1) testCol++;
        if (pressedKey == DOWN && testRow < ROWS - 1) testRow++;

        window.clear(sf::Color::Black);
        for (int r = 0; r < ROWS; r++)
        {
            for (int c = 0; c < COLS; c++)
            {
                int value = board[r][c];
                if (r == testRow && c == testCol) value = 3;

                block.setFillColor(colors[value]);
                block.setPosition({ BOARD_X + c * CELL + 1, BOARD_Y + r * CELL + 1 });
                window.draw(block);
            }
        }
        drawSidePanel(window, font);
        window.display();
    }
}