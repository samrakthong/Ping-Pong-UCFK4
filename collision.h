/*
Names:
Luke Stoltenberg, Sam Rakthong
Usernames:
lst143, tra86
Date:
4/10/2025

Brief: 
Collision handling for ball, paddle, and walls 
*/

#ifndef COLLISION_H
#define COLLISION_H

#include <stdint.h>
#include "paddle.h"
#include "ball.h"

// Bounce off top/bottom walls
void check_side_wall_bounce(Ball_t* ball);

// Detect collision with paddle and bounce if hit
uint8_t check_paddle_hit(Ball_t* ball, Paddle_t* paddle);

// Detect if the ball missed the paddle
uint8_t check_miss(Ball_t* ball, Paddle_t* paddle);

#endif
