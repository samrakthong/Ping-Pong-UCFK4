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
    ball->dx = 0;
    ball->dy = 1;
} 

void ball_move(Ball_t* ball)
{
    ball->x += ball->dx;
    ball->y += ball->dy;
} 

void ball_draw(Ball_t* ball) 
{
    tinygl_point_t point = {ball->x, ball->y};
    tinygl_draw_point(point, 1)
} 

void side_wall_collision(Ball_t* ball) 
{
    if ((ball->x <= 0) || (ball->x >= (TINYGL_HEIGHT - 1))) {
        ball->x *= -1;
    }
}

