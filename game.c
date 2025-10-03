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

#define PACER_RATE 500

int main (void)
{
    system_init ();
    navswitch_init();
    tinygl_init (PACER_RATE);
    pacer_init (PACER_RATE);

    while (1)
    {


    }
}
