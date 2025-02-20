#include "userInput.h"

UserAction_t getButton(int user_input) {
     UserAction_t currentAction = NO_INPUT;
  
    if (user_input == 87 || user_input == 119)  // w
      currentAction = Up;
    else if (user_input == 83 || user_input == 115)  // s
      currentAction = Down;
    else if (user_input == 65 || user_input == 97)  // a
      currentAction = Left;
    else if (user_input == 68 || user_input == 100)  // d
      currentAction = Right;
    else if (user_input == 81 || user_input == 113)  // q
      currentAction = Terminate;
    else if (user_input == 69 || user_input == 101)  // e
      currentAction = Start;
    else if (user_input == 112 || user_input == 80)  // p
      currentAction = Pause;
    else if (user_input == 32) { // spacebar
      currentAction = Action;
    }
    return currentAction;
    }