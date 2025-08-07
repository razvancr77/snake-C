

#include<stdlib.h>
#include"food.h"
#include"snake.h"

void generateFood(FOOD *food,int latime,int  lungime,NOD *snake)
{
  int a,b,valid;
  do
    {
      a=rand()%(lungime-2)+1;
      b=rand()%(latime-2)+1;

      valid=1;
      for(NOD *p=snake;p!=NULL;p=p->urm)
	{
	  if(p->x==a && p->y==b)
	    {
	      valid=0;
	      break;//iesim din for
	    }
	}
      
      if(valid==1)
	{
	  food->x=a;
	  food->y=b;
	  break;
	}
    }while(valid==0);
}

int isFoodEaten(FOOD *food,NOD *snake)
{
  
  if(snake && snake->x==food->x && snake->y==food->y)
    return 1;
  return 0;
}
