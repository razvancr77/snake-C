#ifndef SNAKE_H
#define SNAKE_H


typedef struct nod
{
  int x,y;
  struct nod *urm;
}NOD;

NOD *createNod(int ox,int oy);

void freeSnake(NOD *lista);

void moveSnake(NOD *snake,int X,int Y);

void growSnake(NOD *snake,int x,int y);

void getTailPosition(NOD *snake, int *x, int *y);

int collision(NOD *snake);

#endif
