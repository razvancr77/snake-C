#include "input.h"
#include <stdio.h>
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>


char getch_nonblock(void)
{
  struct termios oldt, newt;
  char ch = 0;
  int oldf;

  // Salvează setările vechi ale terminalului
  tcgetattr(STDIN_FILENO, &oldt);
  newt = oldt;

  // Dezactivează modul canonic și echo
  newt.c_lflag &= ~(ICANON | ECHO);
  tcsetattr(STDIN_FILENO, TCSANOW, &newt);

  // Setează stdin non-blocking
  oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
  fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

  // Încearcă să citești un caracter
  if (read(STDIN_FILENO, &ch, 1) < 0) {
    ch = 0; // Nu s-a apăsat nimic
  }

  // Restaurăm setările
  tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
  fcntl(STDIN_FILENO, F_SETFL, oldf);

  return ch;
}

DIRECTION updateDirection(DIRECTION curent)
{
  char ch = getch_nonblock();
  if (ch == 0)
    return curent;
  switch(ch)
    {
    case 'w':
      {
	if(curent != DOWN)
	  return UP;
	break;
      }
       case 'a':
      {
	if(curent != RIGHT)
	  return LEFT;
	break;
      }
       case 's':
      {
	if(curent != UP)
	  return DOWN;
	break;
      }
       case 'd':
      {
	if(curent != LEFT)
	  return RIGHT;
	break;
      }
    default :
      {
	return curent;
	break;
      }
    }
  return curent;
}
