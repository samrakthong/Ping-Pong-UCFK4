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
    ball->x = paddle->x - 1;  // start just left of the paddle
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

// Reset ball after a miss
void ball_reset_after_miss(Ball_t* ball, Paddle_t* paddle, bool missed_by_host)
{
    if (missed_by_host) {
        // Ball returns to host paddle
        ball->x = paddle->x - 1;
        ball->y = paddle->y;
    } else {
        // Ball returns to opponent's paddle side
        ball->x = paddle->x + 1;
        ball->y = paddle->y;
    }
    ball->dx = 0;
    ball->dy = 0;
}
