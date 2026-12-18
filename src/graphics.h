#ifndef GRAPHICS_H
#define GRAPHICS_H

#include "constants.h"
#include "game.h"


// Basic drawing operations
void clearScreen(void);
void putPixel(int x, int y, int rgb);
void drawRectangle(int x, int y, int width, int height, int rgb);
void drawRow(int x, int y, int width, int rgb);
void drawColumn(int x, int y, int height, int rgb);

// Game struct drawing
void drawField(void);
void drawPaddle(int x);
void drawBall(float x, float y);
void drawBlockGrid(Block blocks[BLOCK_ROWS][BLOCK_COLS]);
void drawLives(int lives);
void drawW(void);
void drawL(void);

// Game struct clearing
void clearPaddle(int previousX);
void clearBall(int previousX, int previousY);
void clearBlock(int x, int y);

#endif