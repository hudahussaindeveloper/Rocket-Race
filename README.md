Space Mission Simulator
Author: Huda Hussain
Purpose: This program simulates a race between rockets traveling to a space station while avoiding 
randomly spawning asteroids. Demonstrates concurrent programming concepts using POSIX threads.

Technical Features:
- Multi-threaded concurrent execution using pthreads
- Thread synchronization with semaphores
- Real-time terminal display using ncurses
- Dynamic memory management
- Randomized obstacle generation

Header Files: stdio.h, string.h, types.h, stdlib.h, unistd.h, time.h, pthread.h, semaphore.h, curses.h
Libraries: pthread, ncurses

Compilation:
  make spacemission

Execution:
  ./spacemission

Game Mechanics:
- Two rockets (Apollo and Falcon) race from launch pad to space station
- Asteroids spawn randomly and drift toward the launch pad
- Rockets lose fuel when moving backward or colliding with asteroids
- First rocket to reach the station without crashing wins
- Rockets crash when fuel reaches zero

Controls:
- Simulation runs automatically
- Press any key at end to exit
