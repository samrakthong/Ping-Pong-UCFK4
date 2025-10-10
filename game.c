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

#include <stdbool.h>
#include <stdint.h>

#define PACER_RATE 500
#define GAME_RATE 5
#define WIN_CHAR 'W'
#define LOSE_CHAR 'L'

// Game states
typedef enum {
    STATE_INIT,
    STATE_SELECT_HOST,
    STATE_WAIT_SERVE,
    STATE_PLAYING,
    STATE_GAME_OVER
} GameState_t;

void display_char(char c) {
    tinygl_clear();
    tinygl_text(c);
    tinygl_update();
}

int main (void)
{
    system_init ();
    navswitch_init();
    tinygl_init (PACER_RATE);
    pacer_init (PACER_RATE);
    communication_init();

    Paddle_t paddle;
    paddle_init(&paddle);

    Ball_t ball;
    ball_init(&ball);

    uint16_t tick = 0;

    bool is_host = false;
    GameState_t state = STATE_INIT;
    uint16_t tick = 0;

    while (1) {
        pacer_wait();
        tinygl_clear();
        navswitch_update();

        paddle_move(&paddle);

        tick++;
        if (tick >= (PACER_RATE / GAME_RATE)) {
            tick = 0;

            ball_move(&ball);
            check_side_wall_bounce(&ball);

            if (check_paddle_hit(&ball, &paddle)) {
                // bounce handled inside collision
            } else if (check_miss(&ball, &paddle)) {
                // missed: reset ball (for now just reinit)
                ball_init(&ball);
            }
        }

        paddle_draw(&paddle);
        ball_draw(&ball);

        tinygl_update();

    }
}
