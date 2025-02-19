#ifndef USERINPUT_H
#define USERINPUT_H

#include "../../brick_game/include/fsm_interface.h"

/**
 * @file userInput.h
 * @brief обработка ввода(в данном случае клавиатура) от пользователя для
 * передачи сигналов в FSM
 */

//! Макрос определяет нестандартное число ввода(превыщающее нумерацию
//! UserAction_t ) для обеспечения бесперебойной логики программы при отсутствии
//! ввода от игрока
#define NO_INPUT 10

/**
 * @brief Функция принимающая ввод пользователя и обрабатывающая его в сигналы
 * библиотеки при отсутствии ввода отправляет сигнал, не представленный в
 * игровой библиотеке
 *
 * @param[in] user_input не обработанный ввод пользователя
 */
UserAction_t getButton(int user_input) {
  UserAction_t rc = NO_INPUT;

  if (user_input == 87 || user_input == 119)  // w
    rc = Up;
  else if (user_input == 83 || user_input == 115)  // s
    rc = Down;
  else if (user_input == 65 || user_input == 97)  // a
    rc = Left;
  else if (user_input == 68 || user_input == 100)  // d
    rc = Right;
  else if (user_input == 81 || user_input == 113)  // q
    rc = Terminate;
  else if (user_input == 69 || user_input == 101)  // e
    rc = Start;
  else if (user_input == 112 || user_input == 80)  // p
    rc = Pause;
  else if (user_input == 32)  // spacebar
    rc = Action;
  return rc;
}

#endif  // USERINPUT_H