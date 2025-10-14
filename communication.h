/**
 * @file communication.h
 * @date 14 October 2025
 * @authors Luke Stoltenberg (lst143), Sam Rakthong (tra86)
 * @brief IR communication module for Pong game.
 *
 * Provides functions for sending and receiving ball data,
 * host signals, and end-game notifications via infrared UART.
 */

#ifndef COMMUNICATION_H
#define COMMUNICATION_H

#include <stdint.h>
#include <stdbool.h>
#include "ball.h"
#include "ir_uart.h"

// Constants

#define COMM_END_GAME 127  // special code: whole game ended
#define HOST_SIGNAL 'H'

// Functions

/**
 * @brief Initialises the infrared UART module for communication.
 */
void communication_init(void); 

/**
 * @brief Sends the ball’s position and direction data to the opponent board.
 * @param ball Pointer to the ball structure to send.
 */
void communication_send_ball(Ball_t* ball);   

/**
 * @brief Receives and decodes incoming ball or game data.
 *
 * Updates the local ball position and velocity upon reception.
 *
 * @param ball Pointer to the ball structure to update.
 * @return COMM_NEW_BALL (1) if a new ball was received,
 *         COMM_GAME_OVER (2) if an end-of-game signal was received,
 *         COMM_NO_DATA (0) otherwise.
 */
uint8_t communication_receive_ball(Ball_t* ball);

/**
 * @brief Sends an end-of-game signal to the opponent.
 */
void communication_send_loss(void);


/**
 * @brief Sends a host-identification signal ('H') to the opponent.
 */
void communication_send_host_signal(void);


/**
 * @brief Checks for an incoming host-identification signal ('H').
 * @return true if a host signal was received, false otherwise.
 */
bool communication_receive_host_signal(void);

#endif // COMMUNICATION_H
