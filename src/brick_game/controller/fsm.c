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
void handleGameState(GameStruct_t* data);

/**
 * @brief Функция получает внутреннюю структуру данных и на основе сигнала
 * пользователя выполняет обнуление данных и старт новой игры, или инициирует
 * закрытие программы
 * @param[in] data ссылка на внутреннюю структуру данных
 */
void onStartState(GameStruct_t* data);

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
void onPauseState(GameStruct_t* data);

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
  static GameStatement gameState = GStateOnStart;
  return &gameState;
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
GameStruct_t* getGameStruct() {
  static GameStruct_t data = {};
  return &data;
}

void onStartState(GameStruct_t* data) {
  switch (data->action) {
    case Start:
      newGame(data->gameInfo, data->figure, &data->tickTime);
      *data->gameState = GStatePlaying;
      break;
    case Terminate:
      onExitState(data);
      break;
    default:
      break;
  }
}

void onPauseState(GameStruct_t* data) {
  switch (data->action) {
    case Pause:
      data->gameInfo->pause = PAUSE_OFF;
      data->tickTime = clock() + data->pausedTime;
      *data->gameState = GStatePlaying;
      break;
    case Terminate:
      onExitState(data);
      break;
    case Start:
      newGame(data->gameInfo, data->figure, &data->tickTime);
      *data->gameState = GStatePlaying;
      break;
    default:
      break;
  }
}

void handleGameState(GameStruct_t* data) {
  switch (*data->gameState) {
    case GStateOnStart:
      onStartState(data);
      break;
    case GStatePause:
      onPauseState(data);
      break;
    case GStatePlaying:
      onPlayingState(data);
      break;
    case GStateGameOver:
      onGameOverState(data);
      break;
    default:
      break;
  }
}

GameInfo_t updateCurrentState() {
  static GameInfo_t out = {0};
  GameStruct_t* data = getGameStruct();
  updateGameData(data);
  handleGameState(data);
  updateGameField(&out, data);
  handleResourceCleanup(&out, data);
  return out;
}

void handleAction(UserAction_t action) {
  GameStruct_t* data = getGameStruct();
  data->action = action;
}

void onPlayingState(GameStruct_t* data) {
  clock_t currTime = clock();
  double currSpeed = 0;
  const double maxSpeed = 0.9f;
  const double minSpeed = 0.1f;
  const double maxSpeedLevel = 10.0f;

  double duration = (double)(currTime - data->tickTime) / CLOCKS_PER_SEC;
  currSpeed = maxSpeed * (1.0 - (data->gameInfo->speed / maxSpeedLevel));
  if (currSpeed < minSpeed) {
    currSpeed = minSpeed;
  }

  int tickCount = (int)(duration / currSpeed);
  if (tickCount > 0) {
    for (int i = 0; i < tickCount; ++i) {
      collideAndMove(data, Down);
    }
    data->tickTime += (clock_t)(tickCount * currSpeed * CLOCKS_PER_SEC);
  }

  if (*data->gameState == GStatePlaying) switch (data->action) {
      case Pause:
        data->pausedTime = clock() - data->tickTime;
        *data->gameState = GStatePause;
        data->gameInfo->pause = PAUSE_ON_USER;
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

void onGameOverState(GameStruct_t* data) {
  saveHighScore(data->gameInfo->high_score);
  *data->gameState = GStateOnStart;
  data->gameInfo->pause = PAUSE_ON_GAMEOVER;
}

void onExitState(GameStruct_t* data) {
  saveHighScore(data->gameInfo->high_score);
  data->gameInfo->pause = PAUSE_ON_EXITGAME;
  *data->gameState = GStateExit;
}
