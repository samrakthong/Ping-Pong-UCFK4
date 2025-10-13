/*

Names:
Luke Stoltenberg, Sam Rakthong
Usernames: lst143, tra86

Date:
4/10/2025

Brief: 
Data transmission, encoding and decoding

*/

#ifndef COMMUNICATION_H
#define COMMUNICATION_H

#include <stdint.h>
#include <stdbool.h>
#include "ball.h"
#include "ir_uart.h"

#define COMM_END_GAME 127  // special code: whole game ended
#define HOST_SIGNAL 'H'
#define WINNER_SIGNAL 'W'

// Initialise IR communication
void communication_init(void); 

// Encodes the ball's dy and y values into a single char
void communication_send_ball(Ball_t* ball);   

/* Decodes the char into the ball's dy and y values
   Returns:
     1 if new ball data was received and applied
     2 if end-of-game signal received
     0 otherwise */
uint8_t communication_receive_ball(Ball_t* ball);

// Send a signal to the other board that they've won the game
void communication_send_loss(void);

void communication_send_host_signal(void);
bool communication_receive_host_signal(void);

#endif
