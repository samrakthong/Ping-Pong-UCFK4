/*
Put your names, usernames, dates, description of the file etc here

Names:
Luke Stoltenberg, Sam Rakthong

Usernames:
lst143, tra86

Date:
27/9/2025
*/

#include "system.h"
#include "pacer.h"
#include "tinygl.h"
#include "navswitch.h"
#include "paddle.h"
#include "ball.h"
#include "collision.h"
#include "communication.h"

#include <stdint.h>

#define PACER_RATE 500
#define GAME_RATE 5   // ball updates per second

int main(void)
{
    system_init();
    navswitch_init();
    tinygl_init(PACER_RATE);
    pacer_init(PACER_RATE);

    communication_init();   // IR comm setup

    Paddle_t paddle;
    paddle_init(&paddle);

    Ball_t ball;
    ball_init(&ball);

    uint16_t tick = 0;
    uint8_t host = 1;   // only one board is "host" at a time

    while (1) {
        pacer_wait();
        tinygl_clear();

        paddle_move(&paddle);

        if (host) {
            // update ball at fixed rate
            tick++;
            if (tick >= (PACER_RATE / GAME_RATE)) {
                tick = 0;
                ball_move(&ball);
                check_side_wall_bounce(&ball);

                if (check_paddle_hit(&ball, &paddle)) {
                    // bounce handled
                } else if (check_miss(&ball, &paddle)) {
                    // we missed → opponent scores
                    ir_uart_putc(COMM_END_ROUND);
                    host = 0;
                }

                // send ball if it leaves our left side
                if (ball.x < 0) {
                    communication_send_ball(&ball);
                    host = 0;
                }
            }
        }

        // always check for incoming comms
        uint8_t status = communication_receive_ball(&ball);
        if (status == 1) {
            // got ball from opponent
            host = 1;
        } else if (status == 2) {
            // opponent missed → we scored
            ball_init(&ball);   // reset ball for serve
            host = 1;
        } else if (status == 3) {
            // game ended signal
            // could show WIN/LOSE here
        }

        // draw paddle & ball (only if host)
        paddle_draw(&paddle);
        if (host) {
            ball_draw(&ball);
        }

        tinygl_update();
    }
}

