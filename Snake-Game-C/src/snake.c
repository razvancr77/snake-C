#include<stdio.h>
#include<stdlib.h>
#include "snake.h"
#include "config.h"

NOD *createNod(int ox,int oy)
{
  NOD *head=malloc(sizeof(NOD));
  if(head==NULL)
    {
      fprintf(stderr,"NU a avut loc alocarea unui nod!\n");
      return NULL;
    }
  head->x=ox;
  head->y=oy;
  head->urm=NULL;
  return head;
}

void freeSnake(NOD *lista)
{
  while(lista)
    {
      NOD *Q=lista;
      lista=lista->urm;
      free(Q);
    }
}


//(1,0) vizual dreapta
//(0,1) vizual jos(y creste in jos)
//(-1,0) vizual stanga
//(0,-1) vizual sus
void moveSnake(NOD *snake,int X,int Y)
{
  if(!snake)
    return;
  
  int antX=snake->x,antY=snake->y,aux1,aux2;
  snake->x+=X;
  snake->y+=Y;

  //teleportarea prin pereti
  if(snake->x==0)//teleportare prin stanga
    snake->x=LUNGIME-2;
  else
    if(snake->x==LUNGIME-1)//teleportare prin dreapta
      snake->x=1;

  if(snake->y==0)//teleportare pe sus
    snake->y=LATIME-2;
  else
    if(snake->y==LATIME-1)//teleportare pe jos
      snake->y=1;

  
  NOD *p=snake;
  while(p->urm)
    {
      p=p->urm;
      aux1=p->x;
      aux2=p->y;
      
      p->x=antX;
      p->y=antY;
      
      antX=aux1;
      antY=aux2;
    }
}

void growSnake(NOD *snake,int x,int y)//noul nod are coordonatele (x,y)
{
  //presupunem ca nu va fi snake==NULL
  //apelam in  main dupa ce am creat sarpele
  NOD *nou=createNod(x,y);
  NOD *p=snake;
  while(p->urm)
    p=p->urm;
  p->urm=nou;
  
}

void getTailPosition(NOD *snake, int *x, int *y)
{
  NOD *p=snake;
  while(p->urm)
    p=p->urm;
  *x=p->x;
  *y=p->y;
}

int collision(NOD *snake)
{
  if(!snake || !snake->urm)
    return 0;
  for(NOD *p=snake->urm;p!=NULL;p=p->urm)
    if(snake->x==p->x && snake->y==p->y)
      return 1;
  return 0;
  
}
