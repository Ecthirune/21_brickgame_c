

#include <stdio.h>

#include "../back/back.h"
#include "../include/fsm_interface.h"

/**
 * @file input.c
 *
 * @brief Файл содержит функцию получения передачи ввода пользователя в бэкенд.
 */
void userInput(UserAction_t action,
               /** @cond DOXYGEN_IGNORE */ bool hold __attribute__((unused))
               /** @endcond */) {
  handleAction(action);
}
