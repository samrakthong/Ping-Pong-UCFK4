/*

Names:
Luke Stoltenberg, Sam Rakthong

Usernames:
lst143, tra86

Date:
3/10/2025
*/

#include "paddle.h"

void paddle_init(Paddle_t* paddle)
{
    paddle->x = PADDLE_START_COL;
    paddle->y = PADDLE_ROW;
}

void paddle_move(Paddle_t* paddle)
{
   navswitch_update();

   // Move right
    if (navswitch_push_event_p(NAVSWITCH_NORTH)) {
        if ((paddle->x - (PADDLE_SIZE / 2)) > 0) {
            paddle->x--;
        }
    }

    // Move left
    if (navswitch_push_event_p(NAVSWITCH_SOUTH)) {
        if ((paddle->x + (PADDLE_SIZE / 2)) < (TINYGL_HEIGHT - 1)) {
            paddle->x++;
        }
    }
}

void paddle_draw(Paddle_t* paddle)
{
    for (int8_t i = -(PADDLE_SIZE / 2); i <= (PADDLE_SIZE / 2); i++) {
        tinygl_point_t point = {paddle->x + i, paddle->y};
        tinygl_draw_point(point, 1);
    }
}

