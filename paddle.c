/**
 * @file paddle.h
 * @date 14 October 2025
 * @authors
 *      Luke Stoltenberg (lst143)
 *      Sam Rakthong (tra86)
 * @brief Implements paddle control and rendering for the Pong game.
 */

#include "paddle.h"

void paddle_init(Paddle_t* paddle)
{
    paddle->x = PADDLE_START_X;
    paddle->y = PADDLE_START_Y;
}

void paddle_move(Paddle_t* paddle)
{
    // Move up
    if (navswitch_push_event_p(NAVSWITCH_NORTH)) {
        if ((paddle->y - (PADDLE_SIZE / 2)) > 0) {
            paddle->y--;
        }
    }

    // Move down
    if (navswitch_push_event_p(NAVSWITCH_SOUTH)) {
        if ((paddle->y + (PADDLE_SIZE / 2)) < (TINYGL_HEIGHT - 1)) {
            paddle->y++;
        }
    }
}

void paddle_draw(const Paddle_t* paddle)
{
    for (int8_t i = -(PADDLE_SIZE / 2); i <= (PADDLE_SIZE / 2); i++) {
        tinygl_point_t point = {paddle->x, paddle->y + i};
        tinygl_draw_point(point, 1);
    }
}
