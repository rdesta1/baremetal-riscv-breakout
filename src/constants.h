#ifndef CONSTANTS_H
#define CONSTANTS_H

// Screen dimensions
#define SCREEN_WIDTH  320
#define SCREEN_HEIGHT 240

// Game field
#define FIELD_WIDTH  234
#define FIELD_HEIGHT 220

#define FIELD_X ((SCREEN_WIDTH - FIELD_WIDTH) / 2)
#define FIELD_Y 0

// Blocks
#define BLOCK_WIDTH  12
#define BLOCK_HEIGHT 6
#define BLOCK_PADDING 1
#define BLOCK_TOP_PADDING 1

#define BLOCK_ROWS 6
#define BLOCK_COLS 18

#define BLOCK_GRID_X (FIELD_X + 1)
#define BLOCK_GRID_Y (FIELD_Y + BLOCK_TOP_PADDING)

// Paddle
#define PADDLE_WIDTH  30
#define PADDLE_HEIGHT 1
#define PADDLE_FIELD_Y (FIELD_Y + FIELD_HEIGHT)

#define PADDLE_START_X 144
#define PADDLE_MIN_X FIELD_X
#define PADDLE_MAX_X (FIELD_X + FIELD_WIDTH - PADDLE_WIDTH)

// Ball
#define BALL_RADIUS 3

#define BALL_START_X 158.5f
#define BALL_START_Y 50

// Colors
#define BLACK 0
#define WHITE 255
#define FIELD_RGB       255
#define PADDLE_RGB      112
#define BALL_RGB        254
#define BLOCK_START_RGB 149

// Delay
#define DELAY 40000

#endif





