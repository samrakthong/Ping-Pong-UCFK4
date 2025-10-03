/*

Names:
Luke Stoltenberg, Sam Rakthong

Usernames:
lst143, tra86

Date:
4/10/2025

Brief: 

*/

#ifndef BALL_H
#define BALL_H

#include <stdint.h>

typedef struct {
    int8_t x;  // current x position
    int8_t y;  // current y position
    int8_t dx;  // x velocity
    int8_t dy;  // y velocity
} Ball_t;

void ball_init(Ball_t* ball);
void ball_move(Ball_t* ball);
void ball_draw(Ball_t* ball);
void wall_collision(Ball_t* ball);

#endif