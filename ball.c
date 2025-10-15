/**
 * @file ball.c
 * @date 14 October 2025
 * @authors
 *      Luke Stoltenberg (lst143)
 *      Sam Rakthong (tra86)
 * @brief Handles ball position, movement, and direction updates for the Pong game.
 */

#include "ball.h"

void ball_init(Ball_t* ball, Paddle_t* paddle)
{
    ball->x = paddle->x - 2;  // start 2 spaces infront of the paddle
    ball->y = paddle->y;      // aligned with the centre of the paddle
    ball->dx = 0;             // stationary initially
    ball->dy = 0;
}

void ball_move(Ball_t* ball)
{
    ball->x += ball->dx;
    ball->y += ball->dy;
}

void ball_draw(const Ball_t* ball)
{
    tinygl_point_t point = {ball->x, ball->y};
    tinygl_draw_point(point, 1);
}

void ball_start_serve(Ball_t* ball)
{
    ball->dx = -1;  // Send towards opponent 
    ball->dy = 0;   // Straight line serve
}