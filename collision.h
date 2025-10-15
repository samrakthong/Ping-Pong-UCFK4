/**
 * @file collision.h
 * @date 14 October 2025
 * @authors 
 *      Luke Stoltenberg (lst143)
 *      Sam Rakthong (tra86)
 * @brief Collision detection and response for Pong game.
 *        Provides functions to handle ball collisions with paddles and walls,
 *        including bounce logic and miss detection.
 */

#ifndef COLLISION_H
#define COLLISION_H

#include <stdint.h>
#include "paddle.h"
#include "ball.h"

/* --------------------------------------------------------------------------
 *                            FUNCTION PROTOTYPES
 * -------------------------------------------------------------------------- */


/**
 * @brief Reverses the ball’s vertical velocity when hitting the top or bottom wall.
 * 
 * @param ball Pointer to the ball structure.
 */
void check_side_wall_bounce(Ball_t* ball);

/**
 * @brief Detects collision between the ball and paddle, updating direction.
 *        Handles centre, upper, and lower paddle hits differently to vary bounce angles.
 *
 * @param ball Pointer to the ball structure.
 * @param paddle Pointer to the paddle structure.
 * 
 * @return 1 if a paddle hit occurred, 0 otherwise.
 */
uint8_t check_paddle_hit(Ball_t* ball, Paddle_t* paddle);

/**
 * @brief Detects if the ball has passed the paddle without collision.
 * 
 * @param ball Pointer to the ball structure.
 * @param paddle Pointer to the paddle structure.
 * 
 * @return 1 if missed, 0 if not missed.
 */
uint8_t check_miss(Ball_t* ball, Paddle_t* paddle);

#endif // COLLISION_H
