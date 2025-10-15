/**
 * @file game.c
 * @date 14 October 2025
 * @authors
 *      Luke Stoltenberg (lst143)
 *      Sam Rakthong (tra86)
 * @brief Main game logic and state control for the Pong game.
 *
 * This module coordinates all gameplay logic, including game state transitions,
 * player input handling, ball and paddle updates, and IR communication between
 * UCFK4 boards. It manages host selection, serves, scoring, and game resets.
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

// Constants

#define HOST_LED_PIO PIO_DEFINE(PORT_C, 2) // Blue LED used for host/winner indication.
#define PACER_RATE 600                     // System pacer rate (Hz).
#define GAME_RATE 6                        // Game update rate (Hz).



/**
 * @brief Defines the main states of the game.
 */
typedef enum {
    STATE_INIT,
    STATE_SELECT_HOST,
    STATE_WAIT_SERVE,
    STATE_PLAYING,
    STATE_GAME_OVER
} GameState_t;

// Functions

/**
 * @brief Initialises all hardware peripherals, TinyGL, timer, and IR communication.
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
 * @brief Initialises game objects (paddle and ball) for a new game session.
 * @param paddle Pointer to the paddle structure.
 * @param ball Pointer to the ball structure.
 */
static void game_objects_init(Paddle_t* paddle, Ball_t* ball)
{
    paddle_init(paddle);
    ball_init(ball, paddle);
}

/**
 * @brief Handles becoming the host and starting a new game session.
 */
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

/**
 * @brief Detects incoming host signal from the opponent board.
 */
static void game_detect_opponent_host(bool* is_host, bool* ball_owned_by_me, GameState_t* state)
{
    if (!(*is_host) && communication_receive_host_signal()) {
        *is_host = false;
        *ball_owned_by_me = false;
        *state = STATE_WAIT_SERVE;
    }
}

/**
 * @brief Begins serving the ball when the host presses WEST.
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
 * @brief Handles waiting for the first serve from the host.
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
 * @brief Updates local ball physics, collisions, and communication.
 */
static void game_handle_local_ball(Ball_t* ball, Paddle_t* paddle, bool* ball_in_play, bool* ball_owned_by_me,
                                   bool* winner_led_on, GameState_t* state)
{
    // 1. Check paddle collision
    if (check_paddle_hit(ball, paddle)) {
        // already bounced inside check_paddle_hit()
    }
    // 2. Missed paddle or out of bounds
    else if (check_miss(ball, paddle) || ball->x >= TINYGL_WIDTH) {
        communication_send_loss();
        *ball_in_play = false;
        *ball_owned_by_me = false;
        *state = STATE_GAME_OVER;
        *winner_led_on = false;
        return;
    }

    // 3. Move and bounce
    ball_move(ball);
    check_side_wall_bounce(ball);

    // 4. Transfer to opponent
    if (ball->x < 0) {
        communication_send_ball(ball);
        *ball_owned_by_me = false;
        *ball_in_play = true;
    }
}

/**
 * @brief Handles receiving a ball or win signal from the opponent board.
 */
static void game_handle_remote_ball(Ball_t* ball, bool* ball_owned_by_me, bool* ball_in_play, 
                                    bool* winner_led_on, GameState_t* state)
{
    uint8_t comm_result = communication_receive_ball(ball);

    if (comm_result == 1) {              // received ball
        *ball_owned_by_me = true;
        *ball_in_play = true;
    } else if (comm_result == 2) {       // opponent missed
        *ball_in_play = false;
        *state = STATE_GAME_OVER;
        *winner_led_on = true;
    }
}

/**
 * @brief Controls the LED used to indicate victory.
 */
static void display_winner_led(bool winner_on)
{
    if (winner_on)
        pio_output_high(HOST_LED_PIO);
    else
        pio_output_low(HOST_LED_PIO);
}

/**
 * @brief Resets the game state and reinitialises objects for a new round.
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
 * @brief Draws paddle and ball to the display if appropriate.
 */
static void game_draw(const Paddle_t* paddle, const Ball_t* ball, bool ball_in_play, bool ball_owned_by_me)
{
    paddle_draw(paddle);

    if (ball_in_play && ball_owned_by_me)
        ball_draw(ball);

    tinygl_update();
}

// Main Function

/**
 * @brief Entry point for the Pong game.
 *
 * Coordinates all game states and player interaction.
 */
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
