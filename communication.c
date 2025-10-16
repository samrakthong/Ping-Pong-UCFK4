/**
 * @file communication.c
 * @date 14 October 2025
 * @authors 
 *      Luke Stoltenberg (lst143)   
 *      Sam Rakthong (tra86)
 * @brief Implements IR communication for Pong game.
 *        Handles ball data, host identification, and end-of-game
 *        signals between UCFK4 boards.
 */

#include "communication.h"

/* --------------------------------------------------------------------------
 *                        INTERNAL HELPER FUNCTIONS
 * -------------------------------------------------------------------------- */

/**
 * @brief Encodes ball direction and position into a single byte.
 *        Combines dy (-1, 0, 1) and y (0–6) into a single char for compact
 *        IR transmission. The tens digit stores dy (shifted by +1), and the 
 *        ones digit stores y.
 *
 * @param dy Ball vertical velocity.
 * @param y Ball vertical position.
 * 
 * @return Encoded char representing ball state.
 */
static char encode_ball(int8_t dy, int8_t y)
{
    return (char)(((dy + 1) * 10) + y);
}

/**
 * @brief Decodes a byte into ball direction and position.
 *        Extracts dy and y from the tens and ones digits of the encoded value.
 * 
 * @param data Encoded ball data.
 * @param dy Pointer to store ball vertical velocity.
 * @param y Pointer to store ball vertical position.
 */
static void decode_ball(char data, int8_t* dy, int8_t* y)
{
    *dy = (data / 10) - 1;
    *y  = data % 10;
}

/* --------------------------------------------------------------------------
 *                            INITIALISATION
 * -------------------------------------------------------------------------- */

 /**
 * @brief Initialises the infrared UART module for communication.
 */
void communication_init(void)
{
    ir_uart_init();
}

/* --------------------------------------------------------------------------
 *                             BALL COMMUNICATION
 * -------------------------------------------------------------------------- */

 /**
 * @brief Sends the ball's position and velocity to the opponent board.
 * 
 * @param ball Pointer to the Ball_t structure containing position and velocity.
 */
void communication_send_ball(Ball_t* ball)
{
    char data = encode_ball(ball->dy, ball->y);
    ir_uart_putc(data);
}

/**
 * @brief Receives and decodes incoming ball or end-game data.
 *        Updates local ball position and velocity if a new ball is received.
 *
 * @param ball Pointer to the Ball_t structure to update.
 * 
 * @return COMM_NEW_BALL (1) if a new ball was received,
 *         COMM_GAME_OVER (2) if an end-of-game signal was received,
 *         COMM_NO_DATA (0) if no data is available.
 */
uint8_t communication_receive_ball(Ball_t* ball)
{
    if (!ir_uart_read_ready_p()) {
        return COMM_NO_DATA;
    }

    char data = ir_uart_getc();

    if (data == COMM_END_GAME) {
        return COMM_GAME_OVER;
    }

    int8_t dy, y;
    decode_ball(data, &dy, &y);

    // Mirror ball position vertically for the opponent
    ball->x  = 0;
    ball->y  = (TINYGL_HEIGHT - 1) - y;
    ball->dx = 1;
    ball->dy = -dy;

    return COMM_NEW_BALL;
}

/* --------------------------------------------------------------------------
 *                             GAME CONTROL SIGNALS
 * -------------------------------------------------------------------------- */

 /**
 * @brief Sends an end-of-game signal to the opponent board.
 */
void communication_send_loss(void)
{
    ir_uart_putc(COMM_END_GAME);
}

/**
 * @brief Sends a host-identification signal ('H') to the opponent board.
 */
void communication_send_host_signal(void)
{
    ir_uart_putc(HOST_SIGNAL);
}

/**
 * @brief Checks for an incoming host-identification signal ('H').
 *
 * @return true if a host signal was received, false otherwise.
 */
bool communication_receive_host_signal(void)
{
    if (ir_uart_read_ready_p()) {
        char signal = ir_uart_getc();
        return (signal == HOST_SIGNAL);
    }
    return false;
}