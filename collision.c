/*

Names:
Luke Stoltenberg, Sam Rakthong

Usernames:
lst143, tra86

Date:
4/10/2025

Brief: 

*/


void check_side_wall_bounce(Ball_t* ball) 
{
    if ((ball->x <= 0) || (ball->x >= (TINYGL_WIDTH - 1))) {
        ball->dx *= -ball->dx;
    }
}

uint8_t check_paddle_hit(Ball_t* ball, Paddle_t* paddle)
{

}

uint8_t check_miss(Ball_t* ball, Paddle_t* paddle)
{

}
