#include <stdio.h>
#include <stdlib.h>

#include "../back/back.h"
#include "../back/defines.h"

/**
 * @file update.c
 * @brief Файл содержит FSM машину и функции привязанные к состояниям для
 * управления игрой
 */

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

GameInfo_t updateCurrentState() {
  GameStruct_t* data = getGameStruct();
  static GameInfo_t out = {0};

  data->gameInfo = getGameInfo();
  data->figure = getFigureInfo();
  data->gameState = getGameState();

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
  if (!out.field) {
    out.field = initField(20, 10);
    out.next = initField(4, 4);
  }
  if (out.field && out.next) {
    out.score = data->gameInfo->score;
    out.pause = data->gameInfo->pause;
    out.speed = data->gameInfo->speed;
    out.high_score = data->gameInfo->high_score;

    for (int i = 0; i < BACKEND_FIELD_HEIGHT - 4; i++)
      for (int j = 0; j < BACKEND_FIELD_WIDTH; j++)
        out.field[i][j] = data->gameInfo->field[i + 4][j];

    for (int i = 0; i < 4; i++) {
      for (int j = 0; j < 4; j++) {
        if (data->figure->figureBlock[i][j] && data->figure->corner_y + i >= 4)
          out.field[data->figure->corner_y - 4 + i]
                   [data->figure->corner_x + j] =
              data->figure->figureBlock[i][j];
        out.next[i][j] = data->gameInfo->next[i][j];
      }
    }
  } else {
    out.pause = PAUSE_BACKEND_ALLOCATION_FAILED;
  }
  if (out.pause == PAUSE_ON_EXITGAME) {
    freeField(data->gameInfo->field, 24);
    freeField(data->gameInfo->next, 4);
    freeField(data->figure->figureBlock, 4);
  }
  return out;
}

void handleAction(UserAction_t action) {
  GameStruct_t* data = getGameStruct();
  data->action = action;
}

void dropFigure(GameStruct_t* data){
  int code = 5;
  do {
  code = collideCheck(data->gameInfo, data->figure, 1, 0);
  if (code == COLLIDE_CAN_MOVE) moveFigure(data->figure, Down);
  } while (code == COLLIDE_CAN_MOVE);
  stickFigure(data->gameInfo, data->figure);
    code = lineGameOverCheck(data->gameInfo);
    if (code != COLLIDE_TOP_LINE_COLLISION) {
      spawnFigure(data->gameInfo, data->figure);
      spawnNext(data->gameInfo, data->figure);
      code = collideCheck(data->gameInfo, data->figure, 0, 0);
    }
    if (code == COLLIDE_FIGURE_COLLISION ||
        code == COLLIDE_TOP_LINE_COLLISION) {
      *data->gameState = GStateGameOver;
    }
  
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
      case Down:
      case Up:
        collideAndMove(data, data->action);
        break;
      case Action:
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

void collideAndMove(GameStruct_t* data, int direction) {
  int code = 5;
  switch (direction) {
    case Left:
      code = collideCheck(data->gameInfo, data->figure, 0, -1);
      if (code == COLLIDE_CAN_MOVE) moveFigure(data->figure, Left);
      break;
    case Right:
      code = collideCheck(data->gameInfo, data->figure, 0, 1);
      if (code == COLLIDE_CAN_MOVE) moveFigure(data->figure, Right);
      break;
    case Down:
      code = collideCheck(data->gameInfo, data->figure, 1, 0);
      if (code == COLLIDE_CAN_MOVE) moveFigure(data->figure, Down);
      break;
    case Up:
      rotateFigure(data->figure, 1);
      int rotateCode = collideCheck(data->gameInfo, data->figure, 0, 0);
      if (rotateCode != COLLIDE_CAN_MOVE) rotateFigure(data->figure, -1);
      break;
    default:
      break;
  }
  if (code == COLLIDE_STICK_FIGURE) {
    stickFigure(data->gameInfo, data->figure);
    code = lineGameOverCheck(data->gameInfo);
    if (code != COLLIDE_TOP_LINE_COLLISION) {
      spawnFigure(data->gameInfo, data->figure);
      spawnNext(data->gameInfo, data->figure);
      code = collideCheck(data->gameInfo, data->figure, 0, 0);
    }
    if (code == COLLIDE_FIGURE_COLLISION ||
        code == COLLIDE_TOP_LINE_COLLISION) {
      *data->gameState = GStateGameOver;
    }
  }
}
