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
void getButton(int user_input, UserAction_t* action, bool* hold);
 

#endif  // USERINPUT_H