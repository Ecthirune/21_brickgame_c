#include <stdio.h>
#include <stdlib.h>

#include "../back/back.h"
#include "../back/defines.h"

/**
 * @file fsm.c
 * @brief Файл содержит FSM машину и функции привязанные к состояниям для
 * управления игрой
 */

/**
 * @brief Конечный автомат, выполняющий вызов функций соответственно текущему
 * состоянию игры
 * @param[in] data Указатель на бэкенд структуру игровых данных
 */
void handleGameState(GameStruct* data);

/**
 * @brief Функция получает внутреннюю структуру данных и на основе сигнала
 * пользователя выполняет обнуление данных и старт новой игры, или инициирует
 * закрытие программы
 * @param[in] data ссылка на внутреннюю структуру данных
 */
void onStartState(GameStruct* data);

/**
 * @brief Обрабатывает состояние "Пауза".
 *
 * Функция выполняет действия в зависимости от полученного
 * действия пользователя: переход в состояние "Играющая",
 * выход из игры или начало новой игры.
 *
 * @param[in] data Указатель на структуру данных, содержащую информацию
 * о текущем состоянии игры и игрового поля.
 */
void onPauseState(GameStruct* data);

/**
 * @brief Получает указатель на текущее состояние процесса.
 *
 * Эта функция возвращает статический указатель на переменную,
 * содержащую текущее состояние программы. Изначально состояние
 * устанавливается в GStateNone.
 *
 * Является псевдо-синглтоном в рамках возможностей языка C.
 * @return Указатель на текущее состояние программы.
 */
GameStatement* getGameState() {
  static GameStatement game_state = G_STATE_ON_START;
  return &game_state;
}

/**
 * @brief Получает статический указатель на структуру, содержащую информацию о
 * текущем состоянии игры и игрового поля. Эта функция возвращает статический
 * указатель на переменную, содержащую текущее состояние игрового поля.
 * Изначально инициализируется нулями.
 *
 * Является псевдо-синглтоном в рамках возможностей языка C.
 * @return Указатель на структуру.
 */
GameStruct* getGameStruct() {
  static GameStruct data = {};
  return &data;
}

void onStartState(GameStruct* data) {
  switch (data->action) {
    case Start:
      newGame(data->game_info, data->figure, &data->tick_time);
      *data->game_state = G_STATE_PLAYING;
      break;
    case Terminate:
      onExitState(data);
      break;
    default:
      break;
  }
}

void onPauseState(GameStruct* data) {
  switch (data->action) {
    case Pause:
      data->game_info->pause = PAUSE_OFF;
      data->tick_time = clock() + data->paused_time;
      *data->game_state = G_STATE_PLAYING;
      break;
    case Terminate:
      onExitState(data);
      break;
    case Start:
      newGame(data->game_info, data->figure, &data->tick_time);
      *data->game_state = G_STATE_PLAYING;
      break;
    default:
      break;
  }
}

void handleGameState(GameStruct* data) {
  switch (*data->game_state) {
    case G_STATE_ON_START:
      onStartState(data);
      break;
    case G_STATE_PAUSE:
      onPauseState(data);
      break;
    case G_STATE_PLAYING:
      onPlayingState(data);
      break;
    case G_STATE_GAME_OVER:
      onGameOverState(data);
      break;
    default:
      break;
  }
}

GameInfo_t updateCurrentState() {
  static GameInfo_t out = {0};
  GameStruct* data = getGameStruct();
  updateGameData(data);
  handleGameState(data);
  updateGameField(&out, data);
  handleResourceCleanup(&out, data);
  return out;
}

void handleAction(UserAction_t action) {
  GameStruct* data = getGameStruct();
  data->action = action;
}

void onPlayingState(GameStruct* data) {
  clock_t currTime = clock();
  double currSpeed = 0;
  const double maxSpeed = 0.9f;
  const double minSpeed = 0.1f;
  const double maxSpeedLevel = 10.0f;

  double duration = (double)(currTime - data->tick_time) / CLOCKS_PER_SEC;
  currSpeed = maxSpeed * (1.0 - (data->game_info->speed / maxSpeedLevel));
  if (currSpeed < minSpeed) {
    currSpeed = minSpeed;
  }

  int tickCount = (int)(duration / currSpeed);
  if (tickCount > 0) {
    for (int i = 0; i < tickCount; ++i) {
      collideAndMove(data, Down);
    }
    data->tick_time += (clock_t)(tickCount * currSpeed * CLOCKS_PER_SEC);
  }

  if (*data->game_state == G_STATE_PLAYING) switch (data->action) {
      case Pause:
        data->paused_time = clock() - data->tick_time;
        *data->game_state = G_STATE_PAUSE;
        data->game_info->pause = PAUSE_ON_USER;
        break;
      case Left:
      case Right:
      case Action:
        collideAndMove(data, data->action);
        break;
      case Down:
        dropFigure(data);
      default:
        break;
    }
}

void onGameOverState(GameStruct* data) {
  saveHighScore(data->game_info->high_score);
  *data->game_state = G_STATE_ON_START;
  data->game_info->pause = PAUSE_ON_GAMEOVER;
}

void onExitState(GameStruct* data) {
  saveHighScore(data->game_info->high_score);
  data->game_info->pause = PAUSE_ON_EXITGAME;
  *data->game_state = G_STATE_EXIT;
}
