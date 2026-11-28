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

void drawSidePanel(sf::RenderWindow& window, sf::Font& font)
{
    sf::Text text(font);
    string labels[3] = { "SCORE", "LINES", "LEVEL" };
    int values[3] = { score, linesCleared, level };

    for (int i = 0; i < 3; i++)
    {
        float y = 40.f + i * 80.f;

        text.setString(labels[i]);
        text.setCharacterSize(18);
        text.setFillColor(sf::Color(180, 190, 210));
        text.setPosition({ PANEL_X, y });
        window.draw(text);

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

    fout << score << " " << linesCleared << " " << level << "\n";
    fout << next_Piece << "\n";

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

bool loadGame()
{
    std::ifstream fin("savegame.txt");
    if (!fin)
        return false;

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
