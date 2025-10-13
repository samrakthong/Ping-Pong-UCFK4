/*

Names:
Luke Stoltenberg, Sam Rakthong
Usernames: lst143, tra86
Date: 4/10/2025

Brief: 
Handles IR communication for sending/receiving ball data and game outcome
*/

#include "communication.h"

// Initialise IR
void communication_init(void)
{
    ir_uart_init();
}

// Encode dy (-1,0,1) and y position (0–6) into one char
static char encode_ball(int8_t dy, int8_t y)
{
    return (char)(((dy + 1) * 10) + y);
}

// Decode char back into dy and y
static void decode_ball(char data, int8_t* dy, int8_t* y)
{
    *dy = (data / 10) - 1;
    *y  = data % 10;
}

// Send ball data across IR
void communication_send_ball(Ball_t* ball) 
{
    char data = encode_ball(ball->dy, ball->y);
    ir_uart_putc(data);
}

// Receive ball data or signals
uint8_t communication_receive_ball(Ball_t* ball)
{
    if (!ir_uart_read_ready_p()) {
        return 0;  // nothing to read
    }

    char data = ir_uart_getc();

    if (data == COMM_END_GAME) {
        return 2;  // optional: end game
    } else {
        int8_t dy, y;
        decode_ball(data, &dy, &y);

        // Spawn new ball on right edge moving left
        ball->x  = 0;
        ball->y  = (TINYGL_HEIGHT - 1) - y;
        ball->dx = 1;
        ball->dy = -dy;  

        return 1;  // new ball received
    }
}

void communication_send_loss(void)
{
    char winner = WINNER_SIGNAL;
    ir_uart_putc(winner);
}

/** Send 'H' signal to announce that this board is the host */
void communication_send_host_signal(void)
{
    ir_uart_putc(HOST_SIGNAL);
}

/** Check for an incoming host signal ('H') from opponent */
bool communication_receive_host_signal(void)
{
    if (ir_uart_read_ready_p()) {
        char signal = ir_uart_getc();
        return (signal == HOST_SIGNAL);
    }
    return false;
}