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

#define PADDLE_SIZE 3
#define PADDLE_X 4       // starting x position of the paddle 
#define PADDLE_Y 3       // starting y position of the paddle

typedef struct {
    uint8_t x;
    uint8_t y;
} Paddle_t;







#endif