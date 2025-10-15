/**
 * @file ball.c
 * @date 14 October 2025
 * @authors 
 *      Luke Stoltenberg (lst143)
 *      Sam Rakthong (tra86)
 * @brief Handles ball position, movement, and direction updates for the Pong game.
 *        This module provides functions to initialise the ball relative to the paddle,
 *        move the ball according to its velocity, draw it on the display, and start serves.
 */

#include "ball.h"

/* --------------------------------------------------------------------------
 *                            INITIALISATION
 * -------------------------------------------------------------------------- */

/**
 * @brief Initialise ball relative to the player's paddle.
 *        Positions the ball 2 columns in front of the paddle and aligned vertically.
 *        The ball starts stationary.
 * 
 * @param ball Pointer to the Ball_t structure to initialise.
 * @param paddle Pointer to the player's Paddle_t structure.
 */
void ball_init(Ball_t* ball, Paddle_t* paddle)
{
    ball->x = paddle->x - 2;
    ball->y = paddle->y;
    ball->dx = 0;
    ball->dy = 0;
}

/* --------------------------------------------------------------------------
 *                            MOVEMENT
 * -------------------------------------------------------------------------- */

/**
 * @brief Updates the ball's position based on its velocity.
 * 
 * @param ball Pointer to the Ball_t structure.
 */
void ball_move(Ball_t* ball)
{
    ball->x += ball->dx;
    ball->y += ball->dy;
}

/* --------------------------------------------------------------------------
 *                            DISPLAY
 * -------------------------------------------------------------------------- */

/**
 * @brief Draws the ball on the TinyGL display.
 * 
 * @param ball Pointer to the Ball_t structure.
 */
void ball_draw(const Ball_t* ball)
{
    tinygl_point_t point = {ball->x, ball->y};
    tinygl_draw_point(point, 1);
}

/* --------------------------------------------------------------------------
 *                            SERVING
 * -------------------------------------------------------------------------- */

/**
 * @brief Sets the ball velocity to start a serve toward the opponent.
 * 
 * The ball moves in a straight line horizontally.
 * 
 * @param ball Pointer to the Ball_t structure.
 */
void ball_start_serve(Ball_t* ball)
{
    ball->dx = -1;
    ball->dy = 0;
}
