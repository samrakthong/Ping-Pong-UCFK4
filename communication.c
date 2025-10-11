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

// Send a WIN signal to opponent
void communication_send_win(void)
{
    ir_uart_putc(COMM_END_ROUND); // opponent missed
}

// Send a LOSE signal to opponent
void communication_send_lose(void)
{
    ir_uart_putc(COMM_END_GAME);  // optional: end game
}

// Receive ball data or signals
uint8_t communication_receive_ball(Ball_t* ball, Paddle_t* paddle, bool received_from_host)
{
    if (!ir_uart_read_ready_p()) {
        return 0;  // nothing to read
    }

    char data = ir_uart_getc();

    if (data == COMM_END_ROUND) {
        return 2;  // opponent missed
    } else if (data == COMM_END_GAME) {
        return 3;  // optional: end game
    } else {
        int8_t dy, y;
        decode_ball(data, &dy, &y);

        // Spawn the ball two columns away from the receiver's paddle
        if (received_from_host) {
            ball->x  = paddle->x - 1;  // toward host
            ball->dx = 1;              // moving toward host
        } else {
            ball->x  = paddle->x + 1;  // toward opponent
            ball->dx = -1;             // moving toward opponent
        }

        ball->y  = y;   // vertical position from sender
        ball->dy = dy;  // vertical direction from sender

        return 1;  // new ball received
    }
}
