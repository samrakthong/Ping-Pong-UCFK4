/**
 * @file ball.h
 * @date 14 October 2025
 * @authors 
 *      Luke Stoltenberg (lst143)
 *      Sam Rakthong (tra86)
 * @brief Ball management for the Pong game.
 *        Provides functions to initialise, move, draw, and serve the ball.
 */

#ifndef BALL_H
#define BALL_H

#include <stdint.h>
#include <stdbool.h>
#include "tinygl.h"
#include "paddle.h"

/* --------------------------------------------------------------------------
 *                            CONSTANTS
 * -------------------------------------------------------------------------- */

#define BALL_START_X (TINYGL_WIDTH / 2)
#define BALL_START_Y (TINYGL_HEIGHT / 2)

/* --------------------------------------------------------------------------
 *                            STRUCTURES
 * -------------------------------------------------------------------------- */

/**
 * @brief Represents the ball's state.
 */
typedef struct {
    int8_t x;   /** Current x position */
    int8_t y;   /** Current y position */
    int8_t dx;  /** Horizontal velocity */
    int8_t dy;  /** Vertical velocity */
} Ball_t;

/* --------------------------------------------------------------------------
 *                            FUNCTION PROTOTYPES
 * -------------------------------------------------------------------------- */

/**
 * @brief Initialise ball relative to the paddle's position.
 * 
 * @param ball Pointer to Ball_t structure.
 * @param paddle Pointer to the player's Paddle_t structure.
 */
void ball_init(Ball_t* ball, Paddle_t* paddle);

/**
 * @brief Updates ball position based on current velocity.
 * @param ball Pointer to Ball_t structure.
 */
void ball_move(Ball_t* ball);

/**
 * @brief Draws the ball on the TinyGL LED matrix.
 * @param ball Pointer to Ball_t structure.
 */
void ball_draw(const Ball_t* ball);

/**
 * @brief Sets the ball velocity to begin a serve toward the opponent.
 * @param ball Pointer to Ball_t structure.
 */
void ball_start_serve(Ball_t* ball);

#endif // BALL_H
