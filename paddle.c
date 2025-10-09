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
    paddle->x = PADDLE_X;
    paddle->y = PADDLE_Y;
}

void paddle_move(Paddle_t* paddle)
{
   navswitch_update();

   // Move right
    if (navswitch_push_event_p(NAVSWITCH_NORTH)) {
        if ((paddle->y - (PADDLE_SIZE / 2)) > 0) {
            paddle->y--;
        }
    }

    // Move left
    if (navswitch_push_event_p(NAVSWITCH_SOUTH)) {
        if ((paddle->y + (PADDLE_SIZE / 2)) < (TINYGL_HEIGHT - 1)) {
            paddle->y++;
        }
    }
}

void paddle_draw(Paddle_t* paddle)
{
    
    tinygl_point_t point1 = {paddle->x, paddle->y - 1};
    tinygl_point_t point2 = {paddle->x, paddle->y + 1};
    tinygl_draw_line(point1, point2, 1);

}

