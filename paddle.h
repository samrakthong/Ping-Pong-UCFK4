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

#define PADDLE_SIZE 3    // paddle length
#define PADDLE_COL (TINYGL_WIDTH - 1)     // far right starting column of the paddle 
#define PADDLE_START_ROW ((TINYGL_HEIGHT - PADDLE_SIZE) / 2)    // centre starting row of the paddle

typedef struct {
    uint8_t x;      // fixed column position
    uint8_t y;      // top row of paddle
} Paddle_t;

void paddle_init(Paddle_t* paddle);
void paddle_move(Paddle_t* paddle);
void paddle_draw(Paddle_t* paddle);


#endif