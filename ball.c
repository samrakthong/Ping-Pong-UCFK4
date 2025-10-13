/*
Names:
Luke Stoltenberg, Sam Rakthong
Usernames:
lst143, tra86
Date:
4/10/2025
*/

#include "ball.h"
#include "tinygl.h"

// Initialise ball in middle of the board or near paddle
void ball_init(Ball_t* ball, Paddle_t* paddle)
{
    ball->x = paddle->x - 2;  // start just left of the paddle
    ball->y = paddle->y;      // aligned with paddle
    ball->dx = 0;             // stationary initially
    ball->dy = 0;
}

// Move the ball by its velocity
void ball_move(Ball_t* ball)
{
    ball->x += ball->dx;
    ball->y += ball->dy;
}

// Draw the ball on the display
void ball_draw(Ball_t* ball)
{
    tinygl_point_t point = {ball->x, ball->y};
    tinygl_draw_point(point, 1);
}

void ball_start_serve(Ball_t* ball)
{
    ball->dx = -1;  // Send towards opponent 
    ball->dy = 0;   // Straight line serve
}