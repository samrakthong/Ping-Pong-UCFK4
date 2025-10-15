/**
 * @file ball.h
 * @date 14 October 2025
 * @authors
 *      Luke Stoltenberg (lst143)
 *      Sam Rakthong (tra86)
 * @brief Handles ball position, movement, and direction updates for the Pong game.
 *
 * Provides functions to initialise, move, draw and start serving the ball.
 */


#ifndef BALL_H
#define BALL_H

#include <stdint.h>
#include <stdbool.h>
#include "tinygl.h"
#include "paddle.h"

// Constants

#define BALL_START_X (TINYGL_WIDTH / 2)
#define BALL_START_Y (TINYGL_HEIGHT / 2)

/**
 * @brief Structure representing the ball's state.
 */
typedef struct {
    int8_t x;   // current x position
    int8_t y;   // current y position
    int8_t dx;  // x velocity
    int8_t dy;  // y velocity
} Ball_t;

// Functions

/**
 * @brief Initialises the ball relative to the player's paddle position.
 * @param ball Pointer to the ball structure.
 * @param paddle Pointer to the player paddle used for initial positioning.
 */
void ball_init(Ball_t* ball, Paddle_t* paddle);

/**
 * @brief Updates the ball's position according to its velocity.
 * @param ball Pointer to the ball structure.
 */
void ball_move(Ball_t* ball);

/**
 * @brief Renders the ball on the TinyGL display.
 * @param ball Pointer to the ball structure.
 */
void ball_draw(const Ball_t* ball);

/**
 * @brief Sets the ball velocity to begin a serve toward the opponent.
 * @param ball Pointer to the ball structure.
 */
void ball_start_serve(Ball_t* ball);

#endif // BALL_H
