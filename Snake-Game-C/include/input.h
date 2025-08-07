#ifndef INPUT_H
#define INPUT_H

typedef enum
  {
    UP,
    DOWN,
    RIGHT,
    LEFT
  }DIRECTION;

char getch(void);
DIRECTION updateDirection(DIRECTION curent);
#endif
