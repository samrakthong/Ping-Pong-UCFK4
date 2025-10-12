/*
Names:
Luke Stoltenberg, Sam Rakthong
Usernames:
lst143, tra86
Date:
4/10/2025
*/

#include "collision.h"
#include "tinygl.h"

void check_side_wall_bounce(Ball_t* ball) 
{
    // Only bounce off top and bottom walls
    if (ball->y <= 0 || ball->y >= (TINYGL_HEIGHT - 1)) {
        ball->dy = -ball->dy;
    }
}

uint8_t check_paddle_hit(Ball_t* ball, Paddle_t* paddle)
{
    // Ball reaches paddle's column (just before paddle)
    if (ball->x == (paddle->x - 1)) {
        if ((ball->y == 0 && paddle->y <= 1) || (ball->y == (TINYGL_HEIGHT - 1) && paddle->y >= (TINYGL_HEIGHT - 2))) {
            ball->dx = -ball->dx;
        }

        // Centre hit
        else if (ball->y == paddle->y) {
            ball->dx = -ball->dx;
            ball->dy = 0;
            return 1;
        } 
        // Upper hit
        else if (ball->y == (paddle->y - 1)) {
            ball->dx = -ball->dx;
            ball->dy = -1;
            return 1;
        } 
        // Lower hit
        else if (ball->y == (paddle->y + 1)) {
            ball->dx = -ball->dx;
            ball->dy = 1;
            return 1;
        }
    }
    return 0; // No hit
}

uint8_t check_miss(Ball_t* ball, Paddle_t* paddle)
{
    // If ball reaches the column of the paddle but not hitting it vertically
    if (ball->x == (paddle->x- 1)) {
        if (ball->y < (paddle->y - (PADDLE_SIZE / 2)) || 
            ball->y > (paddle->y + (PADDLE_SIZE / 2))) {
            return 1; // Missed
        }
    }
    return 0; // Not missed
}
