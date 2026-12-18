#ifndef GAME_H
#define GAME_H

#include <stdbool.h>

// Game structs //
 
typedef struct
{
    int prevX;
    int x;
} Paddle;

typedef struct
{
    float prevX;
    float prevY;
    float x;
    float y;
    float dx;
    float dy;
} Ball;

typedef struct
{
    int x;
    int y;
    bool active;
} Block;

typedef struct
{
    int lives;
    int score;
    bool alive;
    bool won;
} Run;


// Game entry point //
void runGame(void);

#endif