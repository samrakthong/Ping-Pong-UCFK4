/*

Names:
Luke Stoltenberg, Sam Rakthong

Usernames:
lst143, tra86

Date:
4/10/2025
*/

#include "ball.h"

void ball_init(Ball_t* ball)
{
    ball->x = BALL_START_X;   // start in middle column (col 3)
    ball->y = BALL_START_Y;  // start in middle row (row 4)
    ball->dx = -1;
    ball->dy = 0;
} 

void ball_move(Ball_t* ball)
{
    ball->x += ball->dx;
    ball->y += ball->dy;
} 

void ball_draw(Ball_t* ball) 
{
    tinygl_point_t point = {ball->x, ball->y};
    tinygl_draw_point(point, 1);
} 



