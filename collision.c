/**
 * @file collision.c
 * @date 14 October 2025
 * @authors 
 *      Luke Stoltenberg (lst143) 
 *      Sam Rakthong (tra86)
* @brief Handles ball–paddle and ball–wall collision logic for Pong game.
 *       This module detects collisions between the ball and paddles or walls,
 *       and updates ball velocity accordingly. It also detects when a ball is missed.
 */

#include "collision.h"
#include "tinygl.h"


/* --------------------------------------------------------------------------
 *                            WALL COLLISION
 * -------------------------------------------------------------------------- */

/**
 * @brief Reverses the ball's vertical direction if it hits the top or bottom wall.
 * 
 * @param ball Pointer to the ball structure.
 */
void check_side_wall_bounce(Ball_t* ball) 
{
    if (ball->y <= 0 || ball->y >= (TINYGL_HEIGHT - 1)) {
        ball->dy = -ball->dy;
    }
}

/* --------------------------------------------------------------------------
 *                            PADDLE COLLISION
 * -------------------------------------------------------------------------- */

/**
 * @brief Updates ball direction if it collides with a paddle.
 *        Handles centre, upper, and lower hits differently.
 *
 * @param ball Pointer to the ball structure.
 * @param paddle Pointer to the paddle structure.
 * 
 * @return 1 if the ball hit the paddle, 0 otherwise.
 */
uint8_t check_paddle_hit(Ball_t* ball, Paddle_t* paddle)
{
    if (ball->x == (paddle->x - 1)) {
        // Side wall edge case
        if ((ball->y == 0 && paddle->y <= 1) ||
            (ball->y == (TINYGL_HEIGHT - 1) && paddle->y >= (TINYGL_HEIGHT - 2))) {
            ball->dx = -ball->dx;
        }
        // Centre hit
        else if (ball->y == paddle->y) {
            ball->dx = -ball->dx;
            ball->dy = 0;
            return 1;
        }
        // North hit
        else if (ball->y == (paddle->y - 1)) {
            ball->dx = -ball->dx;
            ball->dy = -1;
            return 1;
        }
        // South hit
        else if (ball->y == (paddle->y + 1)) {
            ball->dx = -ball->dx;
            ball->dy = 1;
            return 1;
        }
    }
    return 0;
}

/* --------------------------------------------------------------------------
 *                            MISS DETECTION
 * -------------------------------------------------------------------------- */

/**
 * @brief Checks if the ball has passed the paddle without collision.
 * 
 * @param ball Pointer to the ball structure.
 * @param paddle Pointer to the paddle structure.
 * 
 * @return 1 if the ball missed the paddle, 0 otherwise.
 */
uint8_t check_miss(Ball_t* ball, Paddle_t* paddle)
{
    if (ball->x == paddle->x) {
        if (ball->y < (paddle->y - (PADDLE_SIZE / 2)) ||
            ball->y > (paddle->y + (PADDLE_SIZE / 2))) {
            return 1;
        }
    }
    return 0;
}
