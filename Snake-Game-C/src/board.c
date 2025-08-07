#include<stdio.h>
#include "board.h"
#include "config.h"
#include "food.h"

void clearScreen()
{
  printf("\033[2J\033[H");
}


void drawBoard(NOD *snake,FOOD *food)
{
  for(int y=0;y<LATIME;y++)
    {
      for(int x=0;x<LUNGIME;x++)
	{
	  if(y==0 || y==LATIME-1 || x==0 || x==LUNGIME-1)
	    printf("#");
	  else
	    {
	      int found=0;
	      int head=0;
	      for(NOD *p=snake;p != NULL;p=p->urm)
		if(p->x==x && p->y==y)
		  {
		    found=1;
		    if(p==snake)
		      head=1;
		    break;
		  }


	      if(found == 1)
		{
		  if(head == 1)
		    printf("0");
		  else
		    printf("o");
		}
	      else
		{
		  if(food->x==x  && food->y==y)
		    printf("$");
		  else
		    printf(" ");
		}
	    }
	}
      printf("\n");
    }
}

