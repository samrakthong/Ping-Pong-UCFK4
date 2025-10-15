/*
* @file game.c
* @brief Main control logic for the Pong Game
* 
* This module handles the main game loop, player inputs, display updates, 
* and board-to-board communication for a two-player Pong game using 
* the UCFK4 development board. 
* 
* @authors 
* Luke Stoltenberg (lst143)
* Sam Rakthong (tra86)
* 
* @date 27/09/2025
*/

#include "system.h"
#include "navswitch.h"
#include "tinygl.h"
#include "pacer.h"
#include "timer.h"
#include "pio.h"

#include "ball.h"
#include "paddle.h"
#include "communication.h"
#include "collision.h"

#include <stdbool.h>
#include <stdint.h>

/* Constants */
#define HOST_LED_PIO PIO_DEFINE(PORT_C, 2)  /** BLue LED indicator pin */
#define PACER_RATE 600                      /** System pacer rate (Hz) */
#define GAME_RATE 6                         /** Game update rate (Hz) */

/** 
 * @enum Gamestate_t 
 * @brief Represents the different states of the Pong game.
 */
typedef enum {
    STATE_INIT,             /** Waiting for host selection */
    STATE_SELECT_HOST,      /** Host selected, waiting to serve */
    STATE_WAIT_SERVE,       /** Client waiting to receive serve */
    STATE_PLAYING,          /** Active gamplay */
    STATE_GAME_OVER         /** Game ended (win or loss) */
} GameState_t;

/**
 * @brief Initialise hardware, libraries, and communication systems. 
 */
static void game_system_init(void)
{
    system_init();
    navswitch_init();
    tinygl_init(PACER_RATE);
    pacer_init(PACER_RATE);
    communication_init();
    timer_init();
}

/**
 * @brief Initialise gam eobjects such as the paddle and ball. 
 * 
 * @param paddle Pointer to the paddle structure. 
 * @param ball Pointer to the ball structure. 
 */
static void game_objects_init(Paddle_t* paddle, Ball_t* ball)
{
    paddle_init(paddle);
    ball_init(ball, paddle);
}

/** 
 * @brief Configure this board as the host and initialise host-specific state.
 * 
 * @param paddle Pointer to paddle structure.
 * @param ball Pointer to ball structure.
 * @param is_host Pointer to host flag.
 * @param ball_in_play Pointer to ball-in-play flag. 
 * @param ball_owned_by_me Pointer to ownership flag. 
 * @param winner_led_on Pointer to winner LED flag. 
 * @param state Pointer to current game state. 
*/ 
static void game_become_host(Paddle_t* paddle, Ball_t* ball, bool* is_host, bool* ball_in_play, 
                                bool* ball_owned_by_me, bool* winner_led_on, GameState_t* state) 
{
    *is_host = true;
    communication_send_host_signal();
    ball_init(ball, paddle);
    *ball_in_play = false;
    *ball_owned_by_me = true;       // Host starts with the ball      
    *winner_led_on = false;
    *state = STATE_SELECT_HOST;
    pio_output_low(HOST_LED_PIO);      
}

/**
 * @brief Detect if the opponent has become the host. 
 * 
 * @param is_host Pointer to host flag.
 * @param ball_owned_by_me Pointer to ownership flag.
 * @param state Pointer to current game state.
 * */
static void game_detect_opponent_host(bool* is_host, bool* ball_owned_by_me, GameState_t* state)
{
    if (!(*is_host) && communication_receive_host_signal()) {
        *is_host = false;
        *ball_owned_by_me = false;
        *state = STATE_WAIT_SERVE;
    }
}

/**
 * @brief Handle the host serving the ball to start the game.
 *
 * @param ball Pointer to ball structure.
 * @param ball_in_play Pointer to ball-in-play flag.
 * @param ball_owned_by_me Pointer to ownership flag.
 * @param state Pointer to current game state.
 */
static void game_handle_serve(Ball_t* ball, bool* ball_in_play,
                              bool* ball_owned_by_me, GameState_t* state)
{
    ball_start_serve(ball);
    *ball_in_play = true;
    *ball_owned_by_me = true;
    *state = STATE_PLAYING;
}

/**
 * @brief Handle the client waiting to receive the served ball.
 *
 * @param ball Pointer to ball structure.
 * @param ball_owned_by_me Pointer to ownership flag.
 * @param ball_in_play Pointer to ball-in-play flag.
 * @param state Pointer to current game state.
 */
static void game_handle_wait_serve(Ball_t* ball,bool* ball_owned_by_me,bool* ball_in_play, GameState_t* state)
{
    uint8_t recv = communication_receive_ball(ball);
    if (recv == 1) {                 // Valid ball received 
        *ball_owned_by_me = true;
        *ball_in_play = true;
        *state = STATE_PLAYING;
    }
}


/**
 * @brief Handle local ball updates and communication when this board owns the ball.
 *
 * @param ball Pointer to ball structure.
 * @param paddle Pointer to paddle structure.
 * @param ball_in_play Pointer to ball-in-play flag.
 * @param ball_owned_by_me Pointer to ownership flag.
 * @param winner_led_on Pointer to winner LED flag.
 * @param state Pointer to current game state.
 */
static void game_handle_local_ball(Ball_t* ball, Paddle_t* paddle, bool* ball_in_play, bool* ball_owned_by_me,
                                   bool* winner_led_on, GameState_t* state)
{
    if (check_paddle_hit(ball, paddle)) {
        // Bounce handled inside check_paddle_hit()
    }
    else if (check_miss(ball, paddle) || ball->x >= TINYGL_WIDTH) {
        communication_send_loss();
        *ball_in_play = false;
        *ball_owned_by_me = false;
        *state = STATE_GAME_OVER;
        *winner_led_on = false;
        return;
    }
    ball_move(ball);
    check_side_wall_bounce(ball);

    if (ball->x < 0) {
        communication_send_ball(ball);
        *ball_owned_by_me = false;
        *ball_in_play = true;
    }
}

/**
 * @brief Handle updates when waiting for a ball or win signal from the opponent.
 *
 * @param ball Pointer to ball structure.
 * @param ball_owned_by_me Pointer to ownership flag.
 * @param ball_in_play Pointer to ball-in-play flag.
 * @param winner_led_on Pointer to winner LED flag.
 * @param state Pointer to current game state.
 */
static void game_handle_remote_ball(Ball_t* ball, bool* ball_owned_by_me, bool* ball_in_play, 
                                    bool* winner_led_on, GameState_t* state)
{
    uint8_t comm_result = communication_receive_ball(ball);

    if (comm_result == 1) {
        *ball_owned_by_me = true;
        *ball_in_play = true;
    } else if (comm_result == 2) {
        *ball_in_play = false;
        *state = STATE_GAME_OVER;
        *winner_led_on = true;
    }
}

/**
 * @brief Display the winner LED (blue) depending on the outcome.
 *
 * @param winner_on Boolean indicating if LED should be ON.
 */
static void display_winner_led(bool winner_on)
{
    if (winner_on)
        pio_output_high(HOST_LED_PIO);
    else
        pio_output_low(HOST_LED_PIO);
}

/**
 * @brief Reset the game after a round ends.
 *
 * @param paddle Pointer to paddle structure.
 * @param ball Pointer to ball structure.
 * @param ball_in_play Pointer to ball-in-play flag.
 * @param ball_owned_by_me Pointer to ownership flag.
 * @param tick Pointer to tick counter.
 * @param winner_led_on Pointer to winner LED flag.
 * @param is_host Pointer to host flag.
 * @param state Pointer to current game state.
 */
static void game_reset(Paddle_t* paddle, Ball_t* ball,
                       bool* ball_in_play, bool* ball_owned_by_me,
                       uint16_t* tick, bool* winner_led_on,
                       bool* is_host, GameState_t* state)
{
    paddle_init(paddle);
    ball_init(ball, paddle);
    *ball_in_play = false;
    *ball_owned_by_me = false;
    *tick = 0;
    *winner_led_on = false;
    *is_host = false;
    pio_output_low(HOST_LED_PIO);
    *state = STATE_INIT;
}

/**
 * @brief Draw paddle and ball on the LED matrix display.
 *
 * @param paddle Pointer to paddle structure.
 * @param ball Pointer to ball structure.
 * @param ball_in_play Boolean indicating if the ball is active.
 * @param ball_owned_by_me Boolean indicating if the local board owns the ball.
 */
static void game_draw(const Paddle_t* paddle, const Ball_t* ball, bool ball_in_play, bool ball_owned_by_me)
{
    paddle_draw(paddle);

    if (ball_in_play && ball_owned_by_me)
        ball_draw(ball);

    tinygl_update();
}

/**
 * @brief Main entry point for the Pong game.
 *
 * Handles game states, user input, ball updates, and board communication.
 */
int main(void)
{
    game_system_init();

    Paddle_t paddle;
    Ball_t ball;

    game_objects_init(&paddle, &ball);

    /* Configure blue LED as output and turn it off initially */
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
                            game_handle_local_ball(&ball, &paddle,&ball_in_play, &ball_owned_by_me, 
                                                    &winner_led_on, &state);   
                        } else {
                            game_handle_remote_ball(&ball, &ball_owned_by_me, &ball_in_play, 
                                                    &winner_led_on, &state);
                        }
                    }
                }
                break;

            case STATE_GAME_OVER:
                tinygl_clear();

                display_winner_led(winner_led_on);

                if (navswitch_push_event_p(NAVSWITCH_PUSH)) {
                    game_reset(&paddle, &ball, &ball_in_play, &ball_owned_by_me, &tick, &winner_led_on, 
                                &is_host, &state);
                }
                break;
        }
        
        game_draw(&paddle, &ball, ball_in_play, ball_owned_by_me);
    }
}
