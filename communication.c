/**
 * @file communication.c
 * @date 14 October 2025
 * @authors Luke Stoltenberg (lst143), Sam Rakthong (tra86)
 * @brief Implements IR communication for Pong game.
 *
 * Handles encoding and transmission of ball data, host identification,
 * and end-of-game signals between UCFK4 boards.
 */

#include "communication.h"

static char encode_ball(int8_t dy, int8_t y)
{
    return (char)(((dy + 1) * 10) + y);
}

static void decode_ball(char data, int8_t* dy, int8_t* y)
{
    *dy = (data / 10) - 1;
    *y  = data % 10;
}

void communication_init(void)
{
    ir_uart_init();
}

void communication_send_ball(Ball_t* ball) 
{
    char data = encode_ball(ball->dy, ball->y);
    ir_uart_putc(data);
}

uint8_t communication_receive_ball(Ball_t* ball)
{
    if (!ir_uart_read_ready_p()) {
        return 0;  // Nothing to read
    }

    char data = ir_uart_getc();

    if (data == COMM_END_GAME) {
        return 2;  // End game
    } else {
        int8_t dy, y;
        decode_ball(data, &dy, &y);

        // Spawn new ball from the opposite side, mirrored vertically
        ball->x  = 0;
        ball->y  = (TINYGL_HEIGHT - 1) - y;
        ball->dx = 1;
        ball->dy = -dy;  

        return 1;  // New ball received
    }
}

void communication_send_loss(void)
{
    ir_uart_putc(COMM_END_GAME);
}

void communication_send_host_signal(void)
{
    ir_uart_putc(HOST_SIGNAL);
}

bool communication_receive_host_signal(void)
{
    if (ir_uart_read_ready_p()) {
        char signal = ir_uart_getc();
        return (signal == HOST_SIGNAL);
    }
    return false;
}