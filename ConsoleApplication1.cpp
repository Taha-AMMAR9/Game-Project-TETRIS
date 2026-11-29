#include <SFML/Graphics.hpp>
#include <fstream>
#include <iostream>
#include <optional>
#include <string>
using namespace std;
// variables for board sizs
const int ROWS = 20, COLS = 10;
const float CELL = 30.f;
const float BOARD_X = 20.f, BOARD_Y = 20.f;
const float PANEL_X = 350.f;

// variables for falling blocks basically feature 6
const int START_SPEED = 30;   // level 1 drops 1 row every 30 frames
const int MAX_SPEED = 5;      // fastest drop limit
const int SPEED_CHANGE = 5;   // 5 frames faster each level
const int START_ROW = 0;
const int START_COL = 3;

int board[ROWS][COLS] = { 0 };
int score = 0;
int linesCleared = 0;
int level = 1;
int next_Piece = 0;
char pieces[7][4][4] = { 0 };

int currentPiece = 0;
char shape[4][4] = { 0 };
int pieceRow = 0;
int pieceCol = 3;

int dropSpeed = START_SPEED;
bool gameOver = false;
int fallCounter = 0;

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

// for Feature 7: Game states using named constants as required by manual
const int MENU = 0;
const int PLAYING = 1;
const int GAME_OVER = 2;
int gameState = MENU;

// This function Draws text on the menu
void drawText(sf::RenderWindow& window, const sf::Font& font, const string& str, int size, sf::Color color, float x, float y)
{
    sf::Text text(font);
    text.setString(str);
    text.setCharacterSize(size);
    text.setFillColor(color);
    text.setPosition({ x, y });
    window.draw(text);
}
//FEATURE 2:  function is loading the pieces from the text file "Pieces"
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
// This function Draws every shape from pieces text file
void drawPiece(sf::RenderWindow& window)
{
    sf::RectangleShape block({ CELL - 2, CELL - 2 });
    block.setFillColor(colors[currentPiece + 1]);

    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            if (shape[i][j] == '#')
            {
                block.setPosition({ BOARD_X + (pieceCol + j) * CELL + 1, BOARD_Y + (pieceRow + i) * CELL + 1 });
                window.draw(block);
            }
        }
    }
}
// STARTING FEATURE 3
// FEATURE 3 : Drawpiece function draws a function from pieces file and this function spawns it in game
void spawnPiece()
{
    currentPiece = next_Piece;
    next_Piece = rand() % 7;

    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            shape[i][j] = pieces[currentPiece][i][j];
        }
    }

    pieceRow = START_ROW;
    pieceCol = START_COL;
}
//FEATURE 3 : CHECKS WHERE  PIECES CAN BE PLACED 
bool canPlace(char shape[4][4], int row, int col)
{
    for (int r = 0; r < 4; r++)
    {
        for (int c = 0; c < 4; c++)
        {
            if (shape[r][c] == '#')
            {
                int boardrow = row + r;
                int boardcol = col + c;

                if (boardcol < 0 || boardcol >= COLS)
                    return false;
                if (boardrow >= ROWS)
                    return false;
                if (boardrow >= 0 && board[boardrow][boardcol] != 0)
                    return false;
            }
        }
    }
    return true;
}

//FEATURE 3 : ROTATES THE SHAPE
void rotateShape(char shape[4][4], char newshape[4][4])
{
    for (int r = 0; r < 4; r++)
    {
        for (int c = 0; c < 4; c++)
        {
            newshape[r][c] = shape[3 - c][r];
        }
    }
}
//STARTING FEATURE 4 OF FALLING AND LOCKING THE SHAPES 
bool canMove(int newrow, int newcol)
{
    for (int i = 0;i < 4;i++) {
        for (int j = 0;j < 4;j++)
        {
            if (shape[i][j] == '#')
            {
                int newBoardRow = newrow + i;
                int  newBoardCol = newcol + j;
                if (newBoardRow >= 10 || newBoardCol < 0 || newBoardRow >= 20)
                    return false;
                if (board[newBoardRow][newBoardCol] != 0)
                    return false;
            }
        }
    }
    return true;
}
//LOCKIN THE SHAPES
void lockPiece()
{
    for (int r = 0; r < 4; r++)
    {
        for (int c = 0; c < 4; c++)
        {
            if (shape[r][c] == '#')
            {
                int boardrow = pieceRow + r;
                int boardcol = pieceCol + c;
                board[boardrow][boardcol] = currentPiece + 1;
            }
        }
    }
}
//FAlling Down the piece
// Feature 6: Update level every 10 lines and increase drop speed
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


//function to check if a row is completely filled or not
bool isrowfull(int r) {
    for (int c = 0;c < COLS;c++) {
        if (board[r][c] == 0) {
            return false;
        }
        
    }
    return true;
}

//FEATRE 5 : FUNCTION WHICH CLEAR THE LINES IFA ROW IS FILLED
void clearLines()
{
    int cleared = 0;

    for (int r = ROWS - 1; r >= 0; r--)
    {
        if (isrowfull(r))
        {
            for (int k = r; k > 0; k--)
                for (int c = 0; c < COLS; c++)
                    board[k][c] = board[k - 1][c];

            for (int c = 0; c < COLS; c++)
                board[0][c] = 0;

            cleared++;
            r++;
        }
    }

    if (cleared == 1) score += 100;
    else if (cleared == 2) score += 300;
    else if (cleared == 3) score += 500;
    else if (cleared == 4) score += 800;

    linesCleared += cleared;
}
void fallDown()
{
    if (canPlace(shape, pieceRow + 1, pieceCol))
    {
        pieceRow++;
    }
    else
    {
        lockPiece();
        clearLines();
        spawnPiece();
        updateLevel();
        checkGameOver(shape);
        if (gameOver) {
            gameState = GAME_OVER;
        }
    }
}
    
//PRESS SPACE TO DROP THE BLOCK
void SpaceDown()
{
    while (canPlace(shape, pieceRow + 1, pieceCol))
    {
        pieceRow++;
    }
    lockPiece();
    clearLines();
    updateLevel();
    spawnPiece();
    checkGameOver(shape);
    if (gameOver) {
        gameState = GAME_OVER;
    }
}


// Feature 6: Draw score, lines, level, and next piece on the right side panel
void drawSidePanel(sf::RenderWindow& window, const sf::Font& font)
{
    string labels[3] = { "SCORE", "LINES", "LEVEL" };
    int values[3] = { score, linesCleared, level };

    for (int i = 0; i < 3; i++)
    {
        float y = 40.f + i * 90.f;
        drawText(window, font, labels[i], 18, sf::Color(180, 190, 210), PANEL_X, y);
        drawText(window, font, to_string(values[i]), 28, sf::Color::White, PANEL_X, y + 24.f);
    }

    drawText(window, font, "NEXT", 18, sf::Color(180, 190, 210), PANEL_X, 320.f);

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



// Feature 7: Reset everything for a brand-new game
void startNewGame()
{
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            board[r][c] = 0;

    score = 0;
    linesCleared = 0;
    level = 1;
    dropSpeed = START_SPEED;
    gameOver = false;
    next_Piece = rand() % 7;
    spawnPiece();
    checkGameOver(shape);
}
// Feature 7:main menu (New Game, Continue, Exit)
void drawMenu(sf::RenderWindow& window, const sf::Font& font)
{
    sf::RectangleShape border({ 440.f, 540.f });
    border.setPosition({ 40.f, 50.f });
    border.setFillColor(sf::Color(20, 20, 35));
    border.setOutlineThickness(2.f);
    border.setOutlineColor(sf::Color::Cyan);
    window.draw(border);

    drawText(window, font, "TETRIS", 52, sf::Color::Cyan, 165.f, 120.f);
    drawText(window, font, "1. New Game (N)", 24, sf::Color::White, 155.f, 250.f);
    drawText(window, font, "2. Continue (C)", 24, sf::Color::White, 155.f, 305.f);
    drawText(window, font, "3. Exit (Esc)", 24, sf::Color::White, 155.f, 360.f);
}
// Feature 7: Game Over screen with Press Enter
void drawGameOver(sf::RenderWindow& window, const sf::Font& font)
{
    sf::RectangleShape border({ 440.f, 540.f });
    border.setPosition({ 40.f, 50.f });
    border.setFillColor(sf::Color(20, 20, 35));
    border.setOutlineThickness(2.f);
    border.setOutlineColor(sf::Color::Red);
    window.draw(border);

    drawText(window, font, "GAME OVER", 44, sf::Color::Red, 125.f, 150.f);
    drawText(window, font, "Final Score: " + to_string(score), 26, sf::Color::White, 165.f, 260.f);
    drawText(window, font, "Press Enter", 24, sf::Color::Yellow, 185.f, 350.f);
}
//feature 8 saves the game in savegame.txt
void saveGame()
{
    std::ofstream fout("savegame.txt");
    if (!fout)
        return;

    // Line 1: Score, lines cleared, and current level
    fout << score << " " << linesCleared << " " << level << "\n";
    // Line 2: Next piece index (0 to 6)
    fout << next_Piece << "\n";

    // Lines 3 to 22: 20x10 board 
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

//feature 8
// feature 8:Empty savegame.txt when a game ends
void clearSave()
{
    std::ofstream fout("savegame.txt", std::ios::trunc);
    fout.close();
}

void updatePlaying(Key pressedKey)
{
    if (pressedKey == LEFT && canPlace(shape, pieceRow, pieceCol - 1))
        pieceCol--;

    if (pressedKey == RIGHT && canPlace(shape, pieceRow, pieceCol + 1))
        pieceCol++;

    if (pressedKey == DOWN)
    {
        if (canPlace(shape, pieceRow + 1, pieceCol))
            pieceRow++;
        else
        {
            lockPiece();
            updateLevel();
            spawnPiece();
            checkGameOver(shape);
            if (gameOver)
                gameState = GAME_OVER;

        }
    }

    if (pressedKey == ROTATE)
    {
        char newshape[4][4];
        rotateShape(shape, newshape);

        if (canPlace(newshape, pieceRow, pieceCol))
        {
            for (int r = 0; r < 4; r++)
                for (int c = 0; c < 4; c++)
                    shape[r][c] = newshape[r][c];
        }
    }
}
void drawPlaying(sf::RenderWindow& window, const sf::Font& font)
{
    sf::RectangleShape block({ CELL - 2, CELL - 2 });

    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            block.setFillColor(colors[board[r][c]]);
            block.setPosition({ BOARD_X + c * CELL + 1, BOARD_Y + r * CELL + 1 });
            window.draw(block);
        }
    }
    drawPiece(window);
    drawSidePanel(window, font);
}
// Handle keyboard input for MENU, PLAYING, and GAME_OVER states
void handleKeyPress(sf::RenderWindow& window)
{
    switch (gameState)
    {
    case MENU:
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::N) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num1))
        {
            startNewGame();
            gameState = PLAYING;
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::C) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num2))
        {
            if (loadGame())
            {
                updateLevel();
                fallCounter = 0;
                gameOver = false;
                spawnPiece();
                gameState = PLAYING;
            }
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Escape) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num3))
            window.close();
        break;

    case PLAYING:
        if ((sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) && canPlace(shape, pieceRow, pieceCol - 1))
            pieceCol--;
        else if ((sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) && canPlace(shape, pieceRow, pieceCol + 1))
            pieceCol++;
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
            fallDown();
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
        {
            char newShape[4][4];
            rotateShape(shape, newShape);
            if (canPlace(newShape, pieceRow, pieceCol))
                for (int r = 0; r < 4; r++)
                    for (int c = 0; c < 4; c++)
                        shape[r][c] = newShape[r][c];
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space))
            SpaceDown();
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Escape))
        {
            saveGame();
            gameState = MENU;
        }
        break;

    case GAME_OVER:
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Enter))
        {
            clearSave();
            gameState = MENU;
        }
        break;
    }
}

int main()
{
    // CHANGES IN MAIN:
    //1) NOW THE GAME CAN ALSO BE OPERATED WITH WSAD KEYS
    //2) CALLING MY NEW FUNCTIONS OF FEATURE 3 AND PREVIOUS FUNCTION 2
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

    sf::RenderWindow window(sf::VideoMode({ 520, 640 }), "Tetris", sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);
    srand(time(0));
    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
            else if (event->is<sf::Event::KeyPressed>())
                handleKeyPress(window);
        }

        window.clear(sf::Color::Black);

        switch (gameState)
        {
        case MENU:
            drawMenu(window, font);
            break;
        case PLAYING:
            fallCounter++;
            if (fallCounter >= dropSpeed)
            {
                fallDown();
                fallCounter = 0;
            }
            drawPlaying(window, font);
            break;
        case GAME_OVER:
            drawGameOver(window, font);
            break;
        }

        window.display();
    }
  
}