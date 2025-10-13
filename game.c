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

/* Handle becoming the host when navswitch is pressed */
static void game_become_host(Paddle_t* paddle, Ball_t* ball, bool* is_host, bool* ball_in_play, 
                                bool* ball_owned_by_me, bool* winner_led_on, GameState_t* state) 
{
    *is_host = true;
    communication_send_host_signal();   // function in communication.c
    ball_init(ball, paddle);
    *ball_in_play = false;
    *ball_owned_by_me = true;           // host starts with the ball
    *winner_led_on = false;
    *state = STATE_SELECT_HOST;
    pio_output_low(HOST_LED_PIO);       // turn off LED
}

/* Detect if the other board has sent a host signal */
static void game_detect_opponent_host(bool* is_host, bool* ball_owned_by_me, GameState_t* state)
{
    if (!(*is_host) && communication_receive_host_signal()) {
        *is_host = false;
        *ball_owned_by_me = false;
        *state = STATE_WAIT_SERVE;
    }
}

static void game_handle_serve(Ball_t* ball, bool* ball_in_play,
                              bool* ball_owned_by_me, GameState_t* state)
{
    ball_start_serve(ball);
    *ball_in_play = true;
    *ball_owned_by_me = true;
    *state = STATE_PLAYING;
}

/* Handle waiting to receive the served ball from the host */
static void game_handle_wait_serve(Ball_t* ball,bool* ball_owned_by_me,bool* ball_in_play, 
                                    GameState_t* state)
{
    uint8_t recv = communication_receive_ball(ball);

    if (recv == 1) {                 // Valid ball received
        *ball_owned_by_me = true;
        *ball_in_play = true;
        *state = STATE_PLAYING;
    }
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
                if (navswitch_push_event_p(NAVSWITCH_PUSH)) {
                    game_become_host(&paddle, &ball, &is_host, &ball_in_play, 
                                    &ball_owned_by_me, &winner_led_on, &state);
                }

                game_detect_opponent_host(&is_host, &ball_owned_by_me, &state);
                break;

            case STATE_SELECT_HOST:
                // Serve the ball when host presses WEST
                if (is_host && navswitch_push_event_p(NAVSWITCH_WEST)) {
                    game_handle_serve(&ball, &ball_in_play, &ball_owned_by_me, &state);
                }
                break;

            case STATE_WAIT_SERVE:
                paddle_move(&paddle);
                if (!ball_owned_by_me) {
                    game_handle_wait_serve(&ball, &ball_owned_by_me, &ball_in_play, &state);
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
