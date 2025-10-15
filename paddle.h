/**
 * @file paddle.h
 * @date 14 October 2025
 * @authors 
 *      Luke Stoltenberg (lst143)
 *      Sam Rakthong (tra86)
 * @brief Paddle module for Pong game.
 *        Provides functions to initialise, move, and draw the player paddle
 *        on the TinyGL LED matrix.
 */

#ifndef PADDLE_H
#define PADDLE_H

#include <stdint.h>
#include "navswitch.h"
#include "tinygl.h"

/* --------------------------------------------------------------------------
 *                            CONSTANTS
 * -------------------------------------------------------------------------- */

#define PADDLE_SIZE 3          /** Paddle length in pixels */
#define PADDLE_START_X 4       /** Starting x position (column) for paddle centre */
#define PADDLE_START_Y 3       /** Starting y position (row) for paddle centre */

/* --------------------------------------------------------------------------
 *                            STRUCTURES
 * -------------------------------------------------------------------------- */

/**
 * @brief Represents a player paddle.
 */
typedef struct {
    uint8_t x;      /** Column position of paddle centre */
    uint8_t y;      /** Row position of paddle centre */
} Paddle_t;

/* --------------------------------------------------------------------------
 *                            FUNCTION PROTOTYPES
 * -------------------------------------------------------------------------- */

/**
 * @brief Initialise the paddle to its default starting coordinates.
 * 
 * @param paddle Pointer to the Paddle_t structure.
 */
void paddle_init(Paddle_t* paddle);

/**
 * @brief Updates the paddle position based on navswitch input (NORTH/SOUTH).
 * 
 * @param paddle Pointer to the Paddle_t structure.
 */
void paddle_move(Paddle_t* paddle);

/**
 * @brief Draws the paddle on the TinyGL display.
 * 
 * @param paddle Pointer to the Paddle_t structure.
 */
void paddle_draw(const Paddle_t* paddle);

#endif // PADDLE_H
