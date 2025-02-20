#include <ncurses.h>
#include <stdbool.h>
#include <time.h>

void sleepMilliseconds(unsigned int milliseconds) {
    clock_t start_time = clock();
    while ((clock() - start_time) * 1000 / CLOCKS_PER_SEC < milliseconds)
      ;
  }
int main()

{
    int previousButton;
    int currentButton;
    bool hold;
    initscr();
    noecho();
    cbreak();
    start_color();
    nodelay(stdscr, TRUE);
    keypad(stdscr, TRUE);
    curs_set(0);
    while (true)
    {
        clear();
        currentButton = getch();
        if (currentButton == previousButton && currentButton != -1)
        hold = true;
        else
        hold = false;
        
        previousButton = currentButton;
        if (hold == true)
        wprintw(stdscr, "%i", currentButton);
        refresh();
        sleepMilliseconds(100); 
    }
}