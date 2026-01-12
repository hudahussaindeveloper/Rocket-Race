#include "types.h"

void initDisplay()
{
  initscr();
  curs_set(0);
  clear();
}

void cleanupDisplay(int row)
{
  move(row, 0);
  addstr("Press any key to exit...");
  getch();
  endwin();
}

void displayText(char *str, int row, int col)
{
  move(row, col);
  addstr(str);
  refresh();
}

int randomNum(int max)
{
  double r = ( (double)rand() / ((double)(RAND_MAX)+(double)(1)) ); 
  return (int)(r * max);
}
