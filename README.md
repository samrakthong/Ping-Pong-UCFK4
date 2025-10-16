# ENCE260 UCFK4 ASSIGNMENT – PONG

**Authors:** Luke Stoltenberg (lst143) and Sam Rakthong (tra86)  
**Date:** 15 October 2025  

---

## Prerequisites
1. Access to a C compiler.
2. Access to a UCFK4.
3. Access to the UCFK4 repository for the drivers, apps, and other necessary files.

## How to Compile and Flash 
1. Navigate to the folder Group_339 folder.
2. Ensure that the UCFK4 is plugged in and the Green power LED is on.
3. To compile and flash the game to the board, type:
    make program
4. Align the IR receiver and IR emitter with your opponents UCFK4 and start the game. 

## How to Play
This is a **two-player Pong-style game** played using two UCFK4 boards with infrared communication.

### Setup
1. Navigate to the correct folder
1. Flash the program to both UCFK4 boards.  
2. Power both boards using USB or battery.  
3. Place them facing each other so the IR transmitters align.  

### Gameplay
- **Press the navswitch (centre push)** on one board to become the **host**.  
  The other board automatically becomes the **opponent**.
- The **host** starts with the ball and can **serve** by pressing **WEST**.
- Each player moves their paddle **up** and **down** using **NAVSWITCH NORTH** and **SOUTH**.
- The ball bounces between the walls and paddles.  
- **If you miss the ball** — meaning it doesn’t hit any of the three LEDs directly in front of your paddle — **the opponent wins!**
- **Blue LED ON = winner**, **OFF = loser**.
- **To restart the game**, both players must press **NAVSWITCH PUSH**.  
  The host/server can then be reselected with another **NAVSWITCH PUSH**.

---

## Controls Summary

| Action | Control |
|--------|----------|
| Become host | Navswitch **PUSH** |
| Serve | Navswitch **WEST** |
| Move up | Navswitch **NORTH** |
| Move down | Navswitch **SOUTH** |
| Restart game | Navswitch **PUSH** after game over |

---

## Important Notes

- Only one player should press the NAVSWITCH PUSH to become host.
- Ensure the boards are within a few centimetres of each other for reliable IR communication.  
- Avoid taking photos or videos during gameplay, as phone cameras can interfere with IR signals.  
- For best results, play in a dimly lit room to reduce ambient light interference.  

---

## AI Statement of Use

ChatGPT was used to assist with:
- Comment formatting and documentation style.  
- Modularising the game code into functions.  
- Clarifying C syntax and structure.  
- Drafting this README layout.  

All game logic, testing, debugging, and final implementation were completed by **Luke Stoltenberg** and **Sam Rakthong**.

---

## Repository Contents

Makefile
game.c
ball.c / ball.h
paddle.c / paddle.h
collision.c / collision.h
communication.c / communication.h
timer.c / timer.h
README.md