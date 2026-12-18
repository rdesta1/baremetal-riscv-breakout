#include <stdbool.h>
#include <stdint.h>

#include "constants.h"
#include "game.h"
#include "graphics.h"

// VGA address //
static volatile uint8_t *VGA = (volatile uint8_t*)0x08000000;


// Basic graphics //

void clearScreen()
{
    for (int i = 0; i < SCREEN_WIDTH * SCREEN_HEIGHT; i++)
        VGA[i] = BLACK;
}

bool validPixel(int x, int y)
{
    return x >= 0 && y >= 0 && x < SCREEN_WIDTH && y < SCREEN_HEIGHT;
}

int calculatePixelIndex(int x, int y)
{
    if (!validPixel(x, y))
        return -1;

    return SCREEN_WIDTH * y + x;
}

void putPixel(int x, int y, int rgb)
{
    int index = calculatePixelIndex(x, y);

    if (index != -1)
        VGA[index] = rgb;
}

// Basic drawing //

void drawRectangle(int x, int y, int width, int height, int rgb)
{
    for (int row = 0; row < height; row++)
        for (int col = 0; col < width; col++)
            putPixel(x + col, y + row, rgb);
}

void drawRow(int x, int y, int width, int rgb)
{
    for (int col = 0; col < width; col++)
        putPixel(x + col, y, rgb);
}

void drawColumn(int x, int y, int height, int rgb)
{
    for (int row = 0; row < height; row++)
        putPixel(x, y + row, rgb);
}


// Game structs drawing //

void drawField()
{
    drawRow(FIELD_X, FIELD_Y, FIELD_WIDTH + 1, FIELD_RGB);
    drawColumn(FIELD_X, FIELD_Y, FIELD_HEIGHT + 1, FIELD_RGB);
    drawColumn(FIELD_X + FIELD_WIDTH, FIELD_Y, FIELD_HEIGHT + 1, FIELD_RGB);
}

void drawPaddle(int x)
{
    drawRectangle(x, PADDLE_FIELD_Y, PADDLE_WIDTH, PADDLE_HEIGHT, PADDLE_RGB);
}

void drawBall(float x, float y)
{
    if (x >= FIELD_X + 1 &&
        x + BALL_RADIUS <= FIELD_X + FIELD_WIDTH - 1 &&
        y >= FIELD_Y + 1 &&
        y + BALL_RADIUS <= FIELD_Y + FIELD_HEIGHT)
    {
        drawRectangle((int)x, (int)y, BALL_RADIUS, BALL_RADIUS, BALL_RGB);
    }
}

void drawBlockGrid(Block blocks[BLOCK_ROWS][BLOCK_COLS])
{
    for (int row = 0; row < BLOCK_ROWS; row++)
        for (int col = 0; col < BLOCK_COLS; col++)
            if (blocks[row][col].active)
                drawRectangle(
                    blocks[row][col].x,
                    blocks[row][col].y,
                    BLOCK_WIDTH,
                    BLOCK_HEIGHT,
                    (BLOCK_START_RGB + col + row) % 180
                );
}

void drawLives(int lives)
{
    const int startX = 10;
    const int startY = 10;
    const int height = 10;

    for (int i = 0; i < 3; i++)
    {
        int color = (i < lives) ? WHITE : BLACK;
        drawColumn(startX + i * 4, startY, height, color);
    }
}

void drawW()
{
    int x = SCREEN_WIDTH / 2;
    int y = SCREEN_HEIGHT / 2;

    drawColumn(x - 10, y, 20, WHITE);
    drawColumn(x + 10, y, 20, WHITE);

    for (int i = 0; i <= 10; i++)
    {
        putPixel(x + i - 1, y + i + 10, WHITE);
        putPixel(x + i, y + i + 10, WHITE);
        
        putPixel(x - i, y + i + 10, WHITE);
        putPixel(x - i + 1, y + i + 10, WHITE);
    }
}

void drawL()
{
    int x = (SCREEN_WIDTH - 30) / 2;
    int y = (SCREEN_HEIGHT - 50) / 2;

    drawColumn(x + 5, y + 25, 20, WHITE);
    drawRow(x + 5, y + 45, 15, WHITE);
}


// Game structs clearing //

void clearPaddle(int previousX)
{
    drawRectangle(
        previousX,
        PADDLE_FIELD_Y,
        PADDLE_WIDTH,
        PADDLE_HEIGHT,
        BLACK
    );
}

void clearBall(int previousX, int previousY)
{
    for (int y = previousY; y < previousY + BALL_RADIUS; y++)
    {
        if (y >= PADDLE_FIELD_Y)
            continue;

        for (int x = previousX; x < previousX + BALL_RADIUS; x++)
        {
            bool isFieldBorder =
                x == FIELD_X || x == FIELD_X + FIELD_WIDTH ||
                y == FIELD_Y;

            putPixel(x, y, isFieldBorder ? FIELD_RGB : BLACK);
        }
    }
}

void clearBlock(int x, int y)
{
    drawRectangle(x, y, BLOCK_WIDTH, BLOCK_HEIGHT, BLACK);
}