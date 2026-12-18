#ifndef PHYSICS_H
#define PHYSICS_H

#include <stdbool.h>

#include "game.h"

// Paddle collision
bool paddleCollision(const Ball ball, const Paddle paddle);
float getPaddleCollision(const Ball ball, const Paddle paddle);

// Field collision
float getWallCollision(const Ball ball);
float getRoofCollision(const Ball ball);

// Block collision
bool blockCollision(const Ball ball, const Block block);
float getBlockCollisionX(const Ball ball, const Block block);
float getBlockCollisionY(const Ball ball, const Block block);

#endif