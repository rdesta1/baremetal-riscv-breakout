#include "constants.h"
#include "game.h"
#include "physics.h"

// Paddle collision //

bool paddleCollision(const Ball ball, const Paddle paddle)
{
    bool horizontalOverlap =
        ball.x + BALL_RADIUS >= paddle.x &&
        ball.x <= paddle.x + PADDLE_WIDTH;

    bool movingDown = ball.dy > 0;
    bool reachedPaddle = ball.y + BALL_RADIUS > PADDLE_FIELD_Y;

    return horizontalOverlap && movingDown && reachedPaddle;
}

float getPaddleCollision(const Ball ball, const Paddle paddle)
{
    float ballCenterX = ball.x + BALL_RADIUS / 2.0f;
    float paddleCenterX = paddle.x + PADDLE_WIDTH / 2.0f;

    float collisionX = ballCenterX - paddleCenterX;
    float paddleQuarter = PADDLE_WIDTH / 4.0f;

    if (collisionX < -paddleQuarter)
        return -0.2f;

    if (collisionX < 0)
        return -0.15f;

    if (collisionX > paddleQuarter)
        return 0.2f;

    if (collisionX > 0)
        return 0.15f;

    return 0;
}


// Field collision //

float getWallCollision(const Ball ball)
{
    if (ball.x <= FIELD_X + 1 ||
        ball.x + BALL_RADIUS >= FIELD_X + FIELD_WIDTH - 1)
        return -ball.dx;

    return ball.dx;
}

float getRoofCollision(const Ball ball)
{
    if (ball.y <= FIELD_Y)
        return -ball.dy;

    return ball.dy;
}


// Block collision //

bool blockCollision(const Ball ball, const Block block)
{
    bool horizontalOverlap =
        ball.x < block.x + BLOCK_WIDTH &&
        ball.x + BALL_RADIUS > block.x;

    bool verticalOverlap =
        ball.y < block.y + BLOCK_HEIGHT &&
        ball.y + BALL_RADIUS > block.y;

    return horizontalOverlap && verticalOverlap;
}

float getBlockCollisionX(const Ball ball, const Block block)
{
    bool hitFromLeft =
        ball.dx > 0 &&
        ball.prevX + BALL_RADIUS <= block.x &&
        ball.x + BALL_RADIUS >= block.x;

    bool hitFromRight =
        ball.dx < 0 &&
        ball.prevX >= block.x + BLOCK_WIDTH &&
        ball.x <= block.x + BLOCK_WIDTH;

    if (hitFromLeft || hitFromRight)
        return -1.005f * ball.dx;

    return ball.dx;
}

float getBlockCollisionY(const Ball ball, const Block block)
{
    bool hitAbove =
        ball.dy > 0 &&
        ball.prevY + BALL_RADIUS <= block.y &&
        ball.y + BALL_RADIUS >= block.y;

    bool hitBelow =
        ball.dy < 0 &&
        ball.prevY >= block.y + BLOCK_HEIGHT &&
        ball.y <= block.y + BLOCK_HEIGHT;

    if (hitAbove || hitBelow)
        return -1.005f * ball.dy;

    return ball.dy;
}