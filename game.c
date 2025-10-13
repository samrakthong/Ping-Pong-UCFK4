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
#define PACER_RATE 600
#define GAME_RATE 6

typedef enum {
    STATE_INIT,
    STATE_SELECT_HOST,
    STATE_WAIT_SERVE,
    STATE_PLAYING,
    STATE_GAME_OVER
} GameState_t;

/* Initialise all hardware, libraries, and communication systems */
static void game_system_init(void)
{
    system_init();
    navswitch_init();
    tinygl_init(PACER_RATE);
    pacer_init(PACER_RATE);
    communication_init();
    timer_init();
}

/* Initialise game objects (paddle and ball) */
static void game_objects_init(Paddle_t* paddle, Ball_t* ball)
{
    paddle_init(paddle);
    ball_init(ball, paddle);
}

int main(void)
{
    game_system_init();

    Paddle_t paddle;
    Ball_t ball;

    game_objects_init(&paddle, &ball);

    // Configure host LED (blue) as output and ensure OFF initially
    pio_config_set(HOST_LED_PIO, PIO_OUTPUT_LOW);

    GameState_t state = STATE_INIT;
    bool is_host = false;
    bool ball_in_play = false;
    bool ball_owned_by_me = false;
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
                    // make a function that does all this. Also make a function in communication.c that tells the other board its not the host
                    is_host = true;
                    ir_uart_putc('H');  // ***** tell the other board you're host with a function in communication
                    ball_init(&ball, &paddle);
                    ball_in_play = false;
                    ball_owned_by_me = true;  // host starts with ball
                    winner_led_on = false;
                    state = STATE_SELECT_HOST;
                    pio_output_low(HOST_LED_PIO);
                }

                // Detect host signal from opponent
                if (!is_host && ir_uart_read_ready_p()) {
                    // make a function that does this, also make another function in communication.c that reads this host message and double checks the signal is 'H'
                    char signal = ir_uart_getc();
                    if (signal == 'H') {
                        is_host = false;
                        ball_owned_by_me = false;
                        state = STATE_WAIT_SERVE;
                    }
                }
                break;

            case STATE_SELECT_HOST:
                // Serve the ball when host presses WEST
                if (is_host && navswitch_push_event_p(NAVSWITCH_WEST)) {
                    // make a function that does this, also make a function in ball.c that starts the serve (e.g. ball.dx = -1, and ball.dy = 0)
                    ball.dx = -1; // ***** function here for server ball
                    ball.dy = 0;
                    ball_in_play = true;
                    ball_owned_by_me = true;
                    state = STATE_PLAYING;
                }
                break;

            case STATE_WAIT_SERVE:
                paddle_move(&paddle);

                // Wait for ball from host
                if (!ball_owned_by_me && ir_uart_read_ready_p()) {
                    // make a function that does this
                    uint8_t recv = communication_receive_ball(&ball);
                    if (recv == 1) {
                        ball_owned_by_me = true;   // now this board owns the ball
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

                        if (ball_owned_by_me) {
                            // Check if it hits this board's paddle
                            if (check_paddle_hit(&ball, &paddle)) {
                                // Ball already bounced inside check_paddle_hit()
                            }

                            // Check if missed paddle
                            else if (check_miss(&ball, &paddle) || ball.x >= TINYGL_WIDTH) {
                                // make a function that does this, and another function in communication.c that sends a lost signal
                                ir_uart_putc(COMM_END_GAME);
                                ball_in_play = false;
                                ball_owned_by_me = false;
                                state = STATE_GAME_OVER;
                                winner_led_on = false;
                                break;
                            }

                            // Move the ball
                            ball_move(&ball);

                            // Bounce off walls
                            check_side_wall_bounce(&ball);

                            // Send ball to opponent if it reaches the top of the screen (e.g. about to enter the opponents screen
                            // make a function called something like "ball_to_other_screen"
                            if (ball.x < 0) {
                                communication_send_ball(&ball);
                                ball_owned_by_me = false; // transfer ownership
                                ball_in_play = true;      // no ball locally now
                            }    
                        }
                        else {

                            // make a function that does all this

                            // Wait for ball from opponent
                            uint8_t comm_result = communication_receive_ball(&ball);
                            if (comm_result == 1) {
                                ball_owned_by_me = true;
                                ball_in_play = true;
                            } else if (comm_result == 2) {
                                // Opponent missed: we win
                                ball_in_play = false;
                                state = STATE_GAME_OVER;
                                winner_led_on = true;
                            }
                        }
                    }
                }
                break;

            case STATE_GAME_OVER:
                tinygl_clear();

                // make a module for this maybe? or should it just be a function?

                // Show winner LED
                if (winner_led_on) {
                    pio_output_high(HOST_LED_PIO);
                } else {
                    pio_output_low(HOST_LED_PIO);
                }

                // Reset game on push
                if (navswitch_push_event_p(NAVSWITCH_PUSH)) {
                    // make a function that does this

                    paddle_init(&paddle);
                    ball_init(&ball, &paddle);
                    ball_in_play = false;
                    ball_owned_by_me = false;
                    tick = 0;
                    winner_led_on = false;
                    is_host = false;
                    pio_output_low(HOST_LED_PIO);

                    state = STATE_INIT;
                }
                break;
        }

        //make a function that does all this
        // Draw game objects
        paddle_draw(&paddle);
        if (ball_in_play && ball_owned_by_me) {
            ball_draw(&ball);
        }
        tinygl_update();
    }
}
