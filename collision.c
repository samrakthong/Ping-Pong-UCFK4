/*

Names:
Luke Stoltenberg, Sam Rakthong

Usernames:
lst143, tra86

Date:
4/10/2025

*/

#include "collision.h"

void check_side_wall_bounce(Ball_t* ball) 
{
    // Bounce off left/right walls
    if ((ball->y <= 0) || (ball->y >= (TINYGL_HEIGHT - 1))) {
        ball->dy = -ball->dy;
    }
}

uint8_t check_paddle_hit(Ball_t* ball, Paddle_t* paddle)
{
    // ball reaches paddle's column
    if (ball->x == (paddle->x - 1)) {
        // Case 1: Ball hits middle of paddle
        if (ball->y == paddle->y) {
            ball->dx = -ball->dx;   // bounce back
            ball->dy = 0;           // no angle
            return 1;
        }
        // Case 2: Ball hits above the paddle centre
        else if (ball->y == (paddle->y - 1)) {
            ball->dx = -ball->dx;   // bounce back
            ball->dy = -1;          // angle ball upwards
            return 1;
        }
        // Case 3: Ball hits below the paddle centre
        else if (ball->y == (paddle->y + 1)) {
            ball->dx = -ball->dx;   // bounce back
            ball->dy = 1;           // angle ball downwards
            return 1;
        }
    }
    return 0;   // no hit
}

uint8_t check_miss(Ball_t* ball, Paddle_t* paddle)
{
    // If ball reaches paddle column but outside paddle vertical span
    if (ball->x == paddle->x) {
        if (ball->y < (paddle->y - 1) || ball->y > (paddle->y + 1)) {
            return 1; // missed paddle
        }
    }
    return 0;
}