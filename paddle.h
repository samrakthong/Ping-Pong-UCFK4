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
#define PADDLE_START_COL (TINYGL_HEIGHT / 2)     // starting column for the centre of the paddle  
#define PADDLE_ROW (TINYGL_WIDTH - 1)    // fixed row for the paddle

typedef struct {
    uint8_t x;      
    uint8_t y;      
} Paddle_t;

void paddle_init(Paddle_t* paddle);
void paddle_move(Paddle_t* paddle);
void paddle_draw(Paddle_t* paddle);


#endif