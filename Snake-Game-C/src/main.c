#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "board.h"
#include "food.h"
#include "snake.h"
#include "config.h"
#include "input.h"
#include "scor.h"

#include <unistd.h>

int main()
{
  //am observat ca afisarea tablei produce urmatoarea problema
  // caractere pe orizontala sunt mult mai apropiate fata de carele pe verticala
  //fapt ce duce la iluzia ca pe verticala viteza e mai mare decat pe orizontala
  //asa ca pentru acest terminal din linux am echilibrat cele doua viteze
  
  int verticalSpeed=150000,orizontalSpeed=100000;
  srand(time(NULL));  // inițializare pentru rand()
  int scor=0;//cate segmente de coada are sarpele/cat a mancat
  
  // Creez șarpele
  int startX = rand() % (LUNGIME - 2) + 1;
  int startY = rand() % (LATIME - 2) + 1;
  NOD *snake = createNod(startX, startY);
  
  // Creez mâncarea
  FOOD food;
  generateFood(&food, LATIME, LUNGIME, snake);

  
  drawBoard(snake, &food);//imagine initiala
  DIRECTION directie=RIGHT;//va merge automat spre dreapta

  //aflam scorul maxim atins
  int init=0,ok;
  if(trebuieInitializat("record.bin") != 0)//intra in if la prima incercare a jocului
    init=initializare_scorRecord("record.bin");
  if(init != 0)//trebuie initializat fisierul pentru ca nu exista 
    {
      ok=0;
      ok=initializare_scorRecord("record.bin");
      if(ok != 0)
	{
	  fprintf(stderr,"Eroare 1\n");
	  freeSnake(snake);
	  return 1;
	}
    }
  int high_score=read_score("record.bin");
  if(high_score == -1)//esueaza functia
    {
      fprintf(stderr,"Eroare 2\n");
      freeSnake(snake);
      return 1;
    }

  
  //bucla principala a jocului(cat timp nu se mananca)
  while(!collision(snake))
    {
      directie = updateDirection(directie);//primeste o noua directie(sau tot aia)
      //se decodeaza directia
      int dx=0,dy=0;
      switch(directie)
	{
	case LEFT:
	  {
	    dx=-1;
	    break;
	  }
	case RIGHT:
	  {
	    dx=1;
	    break;
	  }
	case UP:
	  {
	    dy=-1;
	    break;
	  }
        case DOWN:
	  {
	    dy=1;
	    break;
	  }
	}
      //acum putem afla locatia noua a capului
      int tail_x,tail_y;//coordonatele cozii inainte de miscare
      getTailPosition(snake, &tail_x, &tail_y);
      moveSnake(snake,dx,dy);
      
      //sarpele a mancat
      if(isFoodEaten(&food,snake)==1)
	{
	  generateFood(&food,LATIME,LUNGIME,snake);
	  growSnake(snake,tail_x,tail_y);
	  scor++;
	}

      //stergem vechia stare a jocului si o afisam pe cea noua
      clearScreen();
      drawBoard(snake, &food);
      printf("\nSCORE : %d\n",scor);
      printf("HIGH SCORE : %d\n",high_score);

      //adaptam viteza sarpelui la directia in care merge ca sa fiu total uniforma
      int viteza;
      if(directie == LEFT || directie == RIGHT)
	viteza=orizontalSpeed;
      else
	viteza=verticalSpeed;
      usleep(viteza);

      
    }

  //in acest moment jocul s-a terminat(sarpele s-a muscat)
  clearScreen();
  printf("GAME OVER!\n");
  printf("\nSCORE : %d",scor);

  //afisarea de final si actualizarea scorului record
  if(scor > high_score)
    {
      ok=0;
      ok=update_score("record.bin",scor);

      if(ok != 0)
	{
	  fprintf(stderr,"Eroare 3\n");
	  freeSnake(snake);
	  return 1;
	}
      printf(" (NEW HIGH SCORE)\n");
    }
  else
    printf("\nHigh score: %d\n",high_score);
  printf("\n");
  freeSnake(snake);
  return 0;
}
