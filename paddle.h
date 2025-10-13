/*
Names:
Luke Stoltenberg, Sam Rakthong
Usernames:
lst143, tra86
Date:
3/10/2025

Brief: 
Contains functions related to initialising the paddle and its movement with the navigation switch
*/

#ifndef PADDLE_H
#define PADDLE_H

#include <stdint.h>
#include "navswitch.h"
#include "tinygl.h"

// Paddle configuration
#define PADDLE_SIZE 3          // Paddle length
#define PADDLE_START_X 4       // Starting column for the centre of the paddle
#define PADDLE_START_Y 3       // Starting row for the centre of the paddle (row index)

typedef struct {
    uint8_t x;      // column position
    uint8_t y;      // row position
} Paddle_t;

// Functions
void paddle_init(Paddle_t* paddle);
void paddle_move(Paddle_t* paddle);
void paddle_draw(const Paddle_t* paddle);

#endif
