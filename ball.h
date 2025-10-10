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
#include "tinygl.h"

// Starting position (middle of the board)
#define BALL_START_X (TINYGL_WIDTH / 2)
#define BALL_START_Y (TINYGL_HEIGHT / 2)

typedef struct {
    int8_t x;   // current x position
    int8_t y;   // current y position
    int8_t dx;  // x velocity
    int8_t dy;  // y velocity
} Ball_t;

void ball_init(Ball_t* ball);
void ball_move(Ball_t* ball);
void ball_draw(Ball_t* ball);


#endif