/*
Names:
Luke Stoltenberg, Sam Rakthong
Usernames:
lst143, tra86
Date:
4/10/2025

Brief: 
Initialises ball, updates movement and draws
*/

#ifndef BALL_H
#define BALL_H

#include <stdint.h>
#include <stdbool.h>
#include "tinygl.h"
#include "paddle.h"

#define BALL_START_X (TINYGL_WIDTH / 2)
#define BALL_START_Y (TINYGL_HEIGHT / 2)

typedef struct {
    int8_t x;   // current x position
    int8_t y;   // current y position
    int8_t dx;  // x velocity
    int8_t dy;  // y velocity
} Ball_t;

// Initialise ball in relation to paddle
void ball_init(Ball_t* ball, Paddle_t* paddle);

// Move the ball according to dx, dy
void ball_move(Ball_t* ball);

// Draw the ball on the display
void ball_draw(Ball_t* ball);

// Reset ball after a miss (useful if you want to reset ball to paddle)
void ball_reset_after_miss(Ball_t* ball, Paddle_t* paddle, bool missed_by_host);

#endif
