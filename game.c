/*
Names:
Luke Stoltenberg, Sam Rakthong
Usernames: lst143, tra86
Date: 27/9/2025
*/

#include "timer.h"
#include "system.h"
#include "pio.h"
#include "pacer.h"
#include "tinygl.h"
#include "navswitch.h"
#include "paddle.h"
#include "ball.h"
#include "collision.h"
#include "communication.h"

#include <stdbool.h>
#include <stdint.h>

#define HOST_LED_PIO PIO_DEFINE(PORT_C, 2)
#define PACER_RATE 500
#define GAME_RATE 7

typedef enum {
    STATE_INIT,
    STATE_SELECT_HOST,
    STATE_WAIT_SERVE,
    STATE_PLAYING,
    STATE_GAME_OVER
} GameState_t;

int main(void)
{
    system_init();
    navswitch_init();
    tinygl_init(PACER_RATE);
    pacer_init(PACER_RATE);
    communication_init();
    timer_init();

    // Configure host LED (blue) as output and ensure OFF initially
    pio_config_set(HOST_LED_PIO, PIO_OUTPUT_LOW);
    pio_output_low(HOST_LED_PIO);

    Paddle_t paddle;
    paddle_init(&paddle);

    Ball_t ball;
    ball_init(&ball, &paddle);

    GameState_t state = STATE_INIT;
    bool is_host = false;
    bool ball_in_play = false;
    bool winner_led_on = false;
    uint16_t tick = 0;

    while (1) {
        pacer_wait();
        navswitch_update();
        tinygl_clear();

        switch (state) {

            case STATE_INIT:
                // Press navswitch to become host
                if (navswitch_push_event_p(NAVSWITCH_PUSH)) {
                    is_host = true;
                    ir_uart_putc('H');  // notify opponent
                    state = STATE_SELECT_HOST;
                    ball_init(&ball, &paddle);
                    pio_output_low(HOST_LED_PIO);
                    winner_led_on = false;
                }

                // Detect host signal from opponent
                if (!is_host && ir_uart_read_ready_p()) {
                    char signal = ir_uart_getc();
                    if (signal == 'H') {
                        is_host = false;
                        state = STATE_WAIT_SERVE;
                    }
                }
                break;

            case STATE_SELECT_HOST:
                paddle_move(&paddle);

                if (is_host && navswitch_push_event_p(NAVSWITCH_WEST)) {
                    // Serve the ball
                    ball.dx = -1;
                    ball.dy = 0;
                    ball_in_play = true;
                    state = STATE_PLAYING;

                    communication_send_ball(&ball);  // send once when serve
                }
                break;

            case STATE_WAIT_SERVE:
                paddle_move(&paddle);

                if (ir_uart_read_ready_p()) {
                    uint8_t recv = communication_receive_ball(&ball, &paddle, is_host);
                    if (recv == 1) {
                        ball_in_play = true;
                        state = STATE_PLAYING;
                    }
                }
                break;

            case STATE_PLAYING:
                paddle_move(&paddle);

                tick++;
                if (tick >= (PACER_RATE / GAME_RATE)) {
                    tick = 0;

                    if (ball_in_play) {
                        ball_move(&ball);
                        check_side_wall_bounce(&ball);

                        // Check miss
                        if (!check_paddle_hit(&ball, &paddle) && check_miss(&ball, &paddle)) {
                            ball_in_play = false;
                            state = STATE_GAME_OVER;
                            winner_led_on = false;
                        }

                        // Send ball to opponent when it reaches their side
                        if ((is_host && ball.x <= 0) || (!is_host && ball.x >= 6)) {
                            communication_send_ball(&ball);
                        }
                    }

                    uint8_t comm_result = communication_receive_ball(&ball, &paddle, is_host);
                    if (comm_result == 2 || comm_result == 3) {
                        // Opponent missed
                        ball_in_play = false;
                        state = STATE_GAME_OVER;
                        winner_led_on = true;
                    }
                }
                break;

            case STATE_GAME_OVER:
                tinygl_clear();

                // Show winner LED
                if (winner_led_on) {
                    pio_output_high(HOST_LED_PIO);
                } else {
                    pio_output_low(HOST_LED_PIO);
                }

                if (navswitch_push_event_p(NAVSWITCH_PUSH)) {
                    paddle_init(&paddle);
                    ball_init(&ball, &paddle);
                    ball_in_play = false;
                    is_host = false;
                    tick = 0;
                    winner_led_on = false;
                    pio_output_low(HOST_LED_PIO);

                    state = STATE_INIT;
                }
                break;
        }

        // Draw game objects
        paddle_draw(&paddle);
        if (ball_in_play) {
            ball_draw(&ball);
        }

        tinygl_update();
    }
}
