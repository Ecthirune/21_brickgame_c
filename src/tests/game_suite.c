
#include <stdio.h>
#include <threads.h>

#include "tests.h"

START_TEST(exit_test1) {
  userInput(10, false);
  updateCurrentState();
  GameStatement* statement = getGameState();
  ck_assert_msg(*statement == GStateOnStart, "GState is not GStateOnStart");
  userInput(Terminate, false);
  updateCurrentState();
  statement = getGameState();
  ck_assert_msg(*statement == GStateExit, "GState is not GStateExit");
}
END_TEST

START_TEST(game_test2) {
  userInput(Start, false);
  updateCurrentState();
  GameStatement* statement = getGameState();
  ck_assert_msg(*statement == GStatePlaying, "GState is not GStatePlaying");
  userInput(Left, false);
  updateCurrentState();
  userInput(Left, false);
  updateCurrentState();
  userInput(Left, false);
  updateCurrentState();
  userInput(Pause, false);
  updateCurrentState();
  statement = getGameState();
  ck_assert_msg(*statement == GStatePause, "GState is not GStatePause");
  userInput(Terminate, false);
  updateCurrentState();
  statement = getGameState();
  ck_assert_msg(*statement == GStateExit, "GState is not GStateExit");
}

START_TEST(game_test3) {
  userInput(Start, false);
  updateCurrentState();
  userInput(Pause, false);
  updateCurrentState();
  userInput(Start, false);
  updateCurrentState();
}

START_TEST(game_test4) {
  userInput(Start, false);
  updateCurrentState();
  userInput(Pause, false);
  updateCurrentState();
  userInput(Pause, false);
  updateCurrentState();
}

START_TEST(game_test5) {
  userInput(Start, false);
  updateCurrentState();
  userInput(Left, false);
  updateCurrentState();
}

START_TEST(game_test6) {
  userInput(Start, false);
  updateCurrentState();
  userInput(Right, false);
  updateCurrentState();
}
START_TEST(game_test7) {
  userInput(Start, false);
  updateCurrentState();
  userInput(Down, false);
  updateCurrentState();
}

START_TEST(game_test8) {
  userInput(Start, false);
  updateCurrentState();
  userInput(Action, false);
  updateCurrentState();
}

START_TEST(game_test9) {
  userInput(Start, false);
  updateCurrentState();
  GameStruct_t* data = getGameStruct();
  collideAndMove(data, Up);
  updateCurrentState();
}

START_TEST(game_test10) {
  userInput(Start, false);
  updateCurrentState();
  for (int i = 0; i < 24; i++) {
    userInput(Down, false);
    updateCurrentState();
  }
}

START_TEST(game_test11) {
  userInput(Start, false);
  updateCurrentState();
  for (int i = 0; i < 100; i++) {
    userInput(Down, false);
    updateCurrentState();
  }
}

START_TEST(game_test12) {
  userInput(Start, false);
  updateCurrentState();
  GameStruct_t* data = getGameStruct();
  data->tickTime = data->tickTime - 1500000;
  updateCurrentState();
}

START_TEST(game_test13) {
  userInput(Start, false);
  updateCurrentState();
  userInput(Up, false);
  updateCurrentState();
  userInput(Up, false);
  updateCurrentState();
  userInput(Up, false);
  updateCurrentState();
  userInput(Up, false);
  updateCurrentState();
  userInput(Up, false);
  updateCurrentState();
}

START_TEST(game_test14) {
  userInput(Start, false);
  updateCurrentState();
  GameStruct_t* data = getGameStruct();
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) data->figure->figureBlock[i][j] = 0;
  }

  data->figure->figureBlock[0][0] = 1;
  data->figure->figureBlock[1][0] = 1;
  data->figure->figureBlock[2][0] = 1;
  data->figure->figureBlock[3][0] = 1;
  data->figure->corner_x = 0;

  for (int i = 1; i < 10; i++) {
    data->gameInfo->field[23][i] = 1;
    data->gameInfo->field[22][i] = 1;
    data->gameInfo->field[21][i] = 1;
    data->gameInfo->field[20][i] = 1;
  }

  userInput(Left, false);
  updateCurrentState();
  userInput(Left, false);
  updateCurrentState();
  for (int i = 0; i < 24; i++) {
    userInput(Down, false);
    updateCurrentState();
  }
  data = getGameStruct();
  ck_assert_msg(data->gameInfo->score == 1500, "Score is not 1500");
}

START_TEST(game_test15) {
  userInput(Start, false);
  updateCurrentState();
  for (int i = 0; i < 400; i++) {
    userInput(Down, false);
    updateCurrentState();
  }
 
  GameStatement* statement = getGameState();
  GameStruct_t* data = getGameStruct();

  ck_assert_msg(*statement == GStateOnStart, "GState is not GStateOnStart");
  userInput(Start, false);
  updateCurrentState();

  for (int i = 0; i< 10; i++)
  data->gameInfo->field[4][i] = 1;

  userInput(Action, false);
  updateCurrentState();
  statement = getGameState();
  ck_assert_msg(*statement == GStateOnStart, "GState is not GStateOnStart");
}

START_TEST(game_test16) {
  userInput(Start, false);
  updateCurrentState();
  GameStruct_t* data = getGameStruct();
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) data->figure->figureBlock[i][j] = 0;
  }

  data->figure->figureBlock[0][0] = 1;
  data->figure->figureBlock[1][0] = 1;
  data->figure->figureBlock[2][0] = 1;
  data->figure->figureBlock[3][0] = 1;
  data->figure->corner_x = 0;

  for (int i = 1; i < 10; i++) {
    data->gameInfo->field[23][i] = 1;
    data->gameInfo->field[22][i] = 1;
    data->gameInfo->field[21][i] = 1;
  }

  userInput(Left, false);
  updateCurrentState();
  userInput(Left, false);
  updateCurrentState();
  for (int i = 0; i < 24; i++) {
    userInput(Down, false);
    updateCurrentState();
  }
  data = getGameStruct();

  ck_assert_msg(data->gameInfo->score == 700, "Score is not 700");
}

START_TEST(game_test17) {
  userInput(Start, false);
  updateCurrentState();
  GameStruct_t* data = getGameStruct();
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) data->figure->figureBlock[i][j] = 0;
  }

  data->figure->figureBlock[0][0] = 1;
  data->figure->figureBlock[1][0] = 1;
  data->figure->figureBlock[2][0] = 1;
  data->figure->figureBlock[3][0] = 1;
  data->figure->corner_x = 0;

  for (int i = 1; i < 10; i++) {
    data->gameInfo->field[23][i] = 1;
    data->gameInfo->field[22][i] = 1;
  }

  userInput(Left, false);
  updateCurrentState();
  userInput(Left, false);
  updateCurrentState();
  for (int i = 0; i < 24; i++) {
    userInput(Down, false);
    updateCurrentState();
  }
  userInput(Down, false);
  updateCurrentState();

  data = getGameStruct();
  ck_assert_msg(data->gameInfo->score == 300, "Score is not 300");
}
START_TEST(game_test18) {
  userInput(Start, false);
  updateCurrentState();
  GameStruct_t* data = getGameStruct();
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) data->figure->figureBlock[i][j] = 0;
  }

  data->figure->figureBlock[0][0] = 1;
  data->figure->figureBlock[1][0] = 1;
  data->figure->figureBlock[2][0] = 1;
  data->figure->figureBlock[3][0] = 1;
  data->figure->corner_x = 0;

  for (int i = 1; i < 10; i++) {
    data->gameInfo->field[23][i] = 1;
  }

  userInput(Left, false);
  updateCurrentState();
  userInput(Left, false);
  updateCurrentState();
  for (int i = 0; i < 24; i++) {
    userInput(Down, false);
    updateCurrentState();
  }
  data = getGameStruct();
  ck_assert_msg(data->gameInfo->score == 100, "Score is not 100");
}

START_TEST(game_test19) {
  userInput(Start, false);
  updateCurrentState();
  GameStruct_t* data = getGameStruct();
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) data->figure->figureBlock[i][j] = 0;
  }

  data->figure->figureBlock[0][0] = 1;
  data->figure->corner_x = 0;

  for (int i = 1; i < 10; i++) {
    for (int j = 4; j < 24; j++) data->gameInfo->field[j][i] = 1;
  }

  data->gameInfo->field[5][0] = 1;

  userInput(Left, false);
  updateCurrentState();
  userInput(Left, false);
  updateCurrentState();
  userInput(Down, false);
  updateCurrentState();
  userInput(Down, false);
  updateCurrentState();
  userInput(Down, false);
  updateCurrentState();
  userInput(Down, false);
  updateCurrentState();
  userInput(Down, false);
  updateCurrentState();
  userInput(Down, false);
  updateCurrentState();
  userInput(Down, false);
  updateCurrentState();

  data = getGameStruct();
  ck_assert_msg(data->gameInfo->score == 300, "Score is not 300");
}
START_TEST(game_test20) {
  userInput(Start, false);
  updateCurrentState();
  GameStruct_t* data = getGameStruct();
  data->gameInfo->speed = 11;
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) data->figure->figureBlock[i][j] = 0;
  }

  data->figure->figureBlock[0][0] = 1;
  data->figure->figureBlock[1][0] = 1;
  data->figure->figureBlock[2][0] = 1;
  data->figure->figureBlock[3][0] = 1;
  data->figure->corner_x = 0;

  for (int i = 1; i < 10; i++) {
    data->gameInfo->field[19][i] = 1;
  }

  userInput(Left, false);
  updateCurrentState();
  userInput(Left, false);
  updateCurrentState();
  data->gameInfo->score = 7000;
  for (int i = 0; i < 24; i++) {
    userInput(Down, false);
    updateCurrentState();
  }
  printf("%i speed\n", data->gameInfo->speed);
  ck_assert_msg(data->gameInfo->speed == 10, "Speed is not 10");
}

START_TEST(game_test21) {
  userInput(Start, false);
  updateCurrentState();
  for (int i = 0; i < 30; i++)
  {
    userInput(Action, false);
    updateCurrentState();
  }
}

START_TEST(game_test22) {
  userInput(Start, false);
  updateCurrentState();
  for (int i = 0; i < 300; i++)
  {
    userInput(Down, false);
    updateCurrentState();
  }
}

Suite* game_suite(void) {
  Suite* s;
  TCase* tc_core;

  s = suite_create("game");

  tc_core = tcase_create("Core");
  tcase_add_test(tc_core, exit_test1);
  tcase_add_test(tc_core, game_test2);
  tcase_add_test(tc_core, game_test3);
  tcase_add_test(tc_core, game_test4);
  tcase_add_test(tc_core, game_test5);
  tcase_add_test(tc_core, game_test6);
  tcase_add_test(tc_core, game_test7);
  tcase_add_test(tc_core, game_test8);
  tcase_add_test(tc_core, game_test9);
  tcase_add_test(tc_core, game_test10);
  tcase_add_test(tc_core, game_test11);
  tcase_add_test(tc_core, game_test12);
  tcase_add_test(tc_core, game_test13);
  tcase_add_test(tc_core, game_test14);
  tcase_add_test(tc_core, game_test15);
  tcase_add_test(tc_core, game_test16);
  tcase_add_test(tc_core, game_test17);
  tcase_add_test(tc_core, game_test18);
  tcase_add_test(tc_core, game_test19);
  tcase_add_test(tc_core, game_test20);
  tcase_add_test(tc_core, game_test21);
  tcase_add_test(tc_core, game_test22);
  suite_add_tcase(s, tc_core);

  return s;
}