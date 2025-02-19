

#include <stdio.h>
#include <stdlib.h>

#ifdef DEB

#else
#include "../gui/cli/front.h"
#endif
#include "include/fsm_interface.h"

/**
 * @file tetris.c
 * @brief Тело программы, связывающей бэкенд и фронт.
 * директива DEB позволяет дебажить программу без использования nCurses.
 * программа вызывает метод отрисовки, который выполняет запрос ввода и отправку
 * логического кода в бэкенд.
 */

#ifdef DEB
UserAction_t getButton(int user_input) {
  UserAction_t rc = 10;

  if (user_input == 'w')
    rc = Up;
  else if (user_input == 's')
    rc = Down;
  else if (user_input == 'a')
    rc = Left;
  else if (user_input == 'd')
    rc = Right;
  else if (user_input == 81 || user_input == 113)  // q
    rc = Terminate;
  else if (user_input == 'e')
    rc = Start;
  else if (user_input == 112 || user_input == 80)  // p
    rc = Pause;
  else if (user_input == 32)  // spacebar
    rc = Action;
  return rc;
}
#endif

int main(void) {
#ifdef DEB
  GameInfo_t gameInfo = {};
  do {
    userInput(getButton(getchar()), false);
    gameInfo = updateCurrentState();
    for (int i = 0; i < 20; i++) {
      for (int j = 0; j < 10; j++) {
        if (gameInfo.field[i][j])
          printf("+");
        else
          printf(" ");
      }
      printf("\n");
    }
  } while (gameInfo.pause != 4);
#else

  startWindows();
  do {
  } while (drawChanges());

#endif

  return 0;
}