#include <stdbool.h>

#include "constants.h"
#include "game.h"
#include "graphics.h"
#include "input.h"
#include "physics.h"


// Game state //

static Paddle paddle;
static Ball ball;
static Block blocks[BLOCK_ROWS][BLOCK_COLS];
static Run run;


// Input //

void waitForButton()
{
    while (!readButton());
    while (readButton());
}

void updatePaddle()
{
    int switchInput = readSwitches();

    if (paddle.x < PADDLE_MAX_X && switchInput == 1)
    {
        paddle.prevX = paddle.x;
        paddle.x++;
    }
    else if (paddle.x > PADDLE_MIN_X && switchInput == 512)
    {
        paddle.prevX = paddle.x;
        paddle.x--;
    }
}


// Ball movement and collision handling //

void startBall(void)
{
    ball.dy = 1;
}

void setBallVelocity(float dx, float dy)
{
    ball.dx = dx;
    ball.dy = dy;
}

void moveBall(void)
{
    ball.prevX = ball.x;
    ball.prevY = ball.y;

    ball.x += ball.dx;
    ball.y += ball.dy;
}

void handlePaddleCollision(void)
{
    if (paddleCollision(ball, paddle))
    {
        ball.y = PADDLE_FIELD_Y - BALL_RADIUS;

        setBallVelocity(getPaddleCollision(ball, paddle), -1);
    }
}

void handleFieldCollision(void)
{
    float nextDx = getWallCollision(ball);
    float nextDy = getRoofCollision(ball);

    if (ball.x <= FIELD_X + 1)
        ball.x = FIELD_X + 1;
    else if (ball.x + BALL_RADIUS >= FIELD_X + FIELD_WIDTH - 1)
        ball.x = FIELD_X + FIELD_WIDTH - 1 - BALL_RADIUS;

    if (ball.y <= FIELD_Y)
        ball.y = FIELD_Y + 1;

    setBallVelocity(nextDx, nextDy);
}

void handleBlockCollision(void)
{
    for (int row = 0; row < BLOCK_ROWS; row++)
        for (int col = 0; col < BLOCK_COLS; col++)
        {
            Block *block = &blocks[row][col];

            if (block->active && blockCollision(ball, *block))
            {
                block->active = false;
                setBallVelocity(
                    getBlockCollisionX(ball, *block),
                    getBlockCollisionY(ball, *block)
                );
                clearBlock(block->x, block->y);
                run.score++;
                return;
            }
        }
}

void updateBall()
{
    moveBall();
    handlePaddleCollision();
    handleFieldCollision();
    handleBlockCollision();
}


// Render game //

void drawGame()
{
    clearBall(ball.prevX, ball.prevY);
    clearPaddle(paddle.prevX);

    drawBall(ball.x, ball.y);
    drawPaddle(paddle.x);
    drawLives(run.lives);
}


// Initialization //

void initPaddle()
{
    paddle.x = PADDLE_START_X;
    paddle.prevX = PADDLE_START_X;
}

void initBall()
{
    ball.x = BALL_START_X;
    ball.y = BALL_START_Y;
    ball.prevX = BALL_START_X;
    ball.prevY = BALL_START_Y;
    ball.dx = 0;
    ball.dy = 0;
}

void initBlocks()
{
    for (int row = 0; row < BLOCK_ROWS; row++)
        for (int col = 0; col < BLOCK_COLS; col++)
        {
            blocks[row][col].x = BLOCK_GRID_X + col * (BLOCK_WIDTH + BLOCK_PADDING);
            blocks[row][col].y = BLOCK_GRID_Y + row * (BLOCK_HEIGHT + BLOCK_PADDING);
            blocks[row][col].active = true;
        }
}

void initRun()
{
    run.score = 0;
    run.lives = 3;
    run.alive = true;
    run.won = false;
}

void initValues()
{
    initPaddle();
    initBall();
    initBlocks();
    initRun();
}

void startGame()
{
    initValues();

    drawField();
    drawBlockGrid(blocks);
    drawGame();

    waitForButton();
    startBall();
}


// Game state management //

void resetPaddle()
{
    paddle.prevX = paddle.x;
    paddle.x = PADDLE_START_X;
}

void resetBall()
{
    ball.x = BALL_START_X;
    ball.y = BALL_START_Y;
    ball.prevX = BALL_START_X;
    ball.prevY = BALL_START_Y;
    ball.dx = 0;
    ball.dy = 0;
}

void decreaseLives()
{
    run.lives--;
}

void resetValues()
{
    resetPaddle();
    resetBall();
}

void resetGame()
{
    if (ball.y >= PADDLE_FIELD_Y)
    {
        decreaseLives();

        if (run.lives > 0)
        {
            clearBall(ball.prevX, ball.prevY);
            resetValues();
            drawGame();

            waitForButton();
            startBall();
        }
        else
            run.alive = false;
    }
}

// More game state management //

void updateRun()
{
    if (run.lives <= 0)
        run.alive = false;

    if (run.score >= BLOCK_ROWS * BLOCK_COLS)
    {
        run.won = true;
        run.alive = false;
    }
}

void updateGame()
{
    updatePaddle();
    updateBall();
    resetGame();
    updateRun();
}

void delay(volatile int delay)
{
    while (delay-- > 0);
    //Delay
}

void runGame()
{
    while (1) 
    {
        clearScreen();
        startGame();
    
        while (run.alive)
        {
            updateGame();
            drawGame();
            delay(DELAY);
        }
        
    
        if (run.won)
            drawW();
        else
            drawL();
        waitForButton();
    }
}
