

#include "back.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "defines.h"

/**
 * @file back.c
 * @brief Файл содержит функции управления данными игры (поле, фигура, следующая
 * фигура, подсчёт очков, таймер), инициализация и освобождение памяти
 */

GameInfo_t* getGameInfo() {
  static GameInfo_t game_info = {};
  if (!game_info.field) {
    srand((unsigned int)time(NULL));
    game_info.field = initField(BACKEND_FIELD_HEIGHT, BACKEND_FIELD_WIDTH);
    game_info.next = initField(FIGURE_LENGTH, FIGURE_WIDTH);
    if (game_info.field == NULL || game_info.next == NULL) {
      game_info.pause = PAUSE_BACKEND_ALLOCATION_FAILED;  // LCOV_EXCL_LINE
    } else {
      game_info.high_score = 0;
      game_info.pause = PAUSE_ON_START;
      game_info.score = 0;
      game_info.speed = 0;
      loadHighScore(&game_info.high_score);
    }
  }
  return &game_info;
}

Figure_t* getFigureInfo() {
  //! статическая переменная, используемая для хранения ссылок на фигуры
  //! тетромино и активной фигуры
  static Figure_t current_figure = {};

  //! структура, содержащая все виды фигур для тетриса с их вариациями поворота
  static Figure figures[MAX_FIGURES] = {
      // square
      {.blocks = {{{0, 7, 7, 0}, {0, 7, 7, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
                  {{0, 7, 7, 0}, {0, 7, 7, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
                  {{0, 7, 7, 0}, {0, 7, 7, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
                  {{0, 7, 7, 0}, {0, 7, 7, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}}},
      // I
      {.blocks = {{{1, 1, 1, 1}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
                  {{0, 0, 1, 0}, {0, 0, 1, 0}, {0, 0, 1, 0}, {0, 0, 1, 0}},
                  {{1, 1, 1, 1}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
                  {{0, 1, 0, 0}, {0, 1, 0, 0}, {0, 1, 0, 0}, {0, 1, 0, 0}}}},
      // L
      {.blocks =
           {
               {{0, 0, 2, 0}, {2, 2, 2, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
               {{0, 2, 0, 0}, {0, 2, 0, 0}, {0, 2, 2, 0}, {0, 0, 0, 0}},
               {{2, 2, 2, 0}, {2, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
               {{2, 2, 0, 0}, {0, 2, 0, 0}, {0, 2, 0, 0}, {0, 0, 0, 0}},
           }},
      // J
      {.blocks =
           {
               {{3, 0, 0, 0}, {3, 3, 3, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
               {{0, 3, 3, 0}, {0, 3, 0, 0}, {0, 3, 0, 0}, {0, 0, 0, 0}},
               {{3, 3, 3, 0}, {0, 0, 3, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
               {{0, 3, 0, 0}, {0, 3, 0, 0}, {3, 3, 0, 0}, {0, 0, 0, 0}},
           }},
      // S
      {.blocks =
           {
               {{0, 4, 4, 0}, {4, 4, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
               {{0, 4, 0, 0}, {0, 4, 4, 0}, {0, 0, 4, 0}, {0, 0, 0, 0}},
               {{0, 4, 4, 0}, {4, 4, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
               {{4, 0, 0, 0}, {4, 4, 0, 0}, {0, 4, 0, 0}, {0, 0, 0, 0}},
           }},
      // Z
      {.blocks =
           {
               {{5, 5, 0, 0}, {0, 5, 5, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
               {{0, 0, 5, 0}, {0, 5, 5, 0}, {0, 5, 0, 0}, {0, 0, 0, 0}},
               {{5, 5, 0, 0}, {0, 5, 5, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
               {{0, 5, 0, 0}, {5, 5, 0, 0}, {5, 0, 0, 0}, {0, 0, 0, 0}},
           }},
      // T
      {.blocks = {
           {{0, 6, 0, 0}, {6, 6, 6, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
           {{0, 6, 0, 0}, {0, 6, 6, 0}, {0, 6, 0, 0}, {0, 0, 0, 0}},
           {{6, 6, 6, 0}, {0, 6, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
           {{0, 6, 0, 0}, {6, 6, 0, 0}, {0, 6, 0, 0}, {0, 0, 0, 0}},
       }}};

  if (!current_figure.figureBlock) {
    for (int i = 0; i< MAX_FIGURES; i++)
    {
      current_figure.figures[i] =  &figures[i];
    }

    current_figure.figureBlock = initField(FIGURE_LENGTH, FIGURE_WIDTH);
    current_figure.corner_x = 0;
    current_figure.corner_y = 0;
    current_figure.figureNumeration = 0;
    current_figure.rotateNumeration = 0;
  }
  return &current_figure;
}

int** initField(const int height, const int width) {
  int code = 1;
  int** board = (int**)malloc(height * sizeof(int*));
  if (board == NULL) {
    code = 0;  // LCOV_EXCL_LINE
  }
  if (code)
    for (int i = 0; i < height && code; ++i) {
      board[i] = (int*)malloc(width * sizeof(int));
      if (board[i] == NULL) {
        for (int j = 0; j < i; ++j) {  // LCOV_EXCL_LINE
          free(board[j]);              // LCOV_EXCL_LINE
        }
        free(board);  // LCOV_EXCL_LINE
        code = 0;     // LCOV_EXCL_LINE
      }
    }

  if (code)
    for (int i = 0; i < height; i++) {
      for (int j = 0; j < width; j++) {
        board[i][j] = 0;
      }
    }

  if (!code) {
    board = NULL;  // LCOV_EXCL_LINE
  }
  return board;
}

void freeField(int** field, const int height) {
  if (field == NULL) return;
  for (int i = 0; i < height; ++i) {
    free(field[i]);
  }
  free(field);
}

void loadHighScore(int* high_score) {
  int code = FILE_OPEN_SUCCES;
  FILE* file = fopen("score.txt", "a+");
  if (file == NULL) {
    code = FILE_OPEN_FAIL;
  }

  if (code == FILE_OPEN_SUCCES) {
    rewind(file);
    int c = fgetc(file);
    if (c == EOF) {
      *high_score = 0;
    } else {
      ungetc(c, file);
      int result = fscanf(file, "%d", high_score);
      if (result != 1) {
        *high_score = 0;
      }
    }
    fclose(file);
  }
}

void saveHighScore(const int highScore) {
  int code = FILE_OPEN_SUCCES;
  FILE* file = fopen("score.txt", "w");
  if (file == NULL) {
    code = FILE_OPEN_FAIL;
  }

  if (code == FILE_OPEN_SUCCES) {
    fprintf(file, "%d\n", highScore);
    fclose(file);
  }
}

int collideCheck(GameInfo_t* gameInfo, Figure_t* figure, const int y,
                 const int x) {
  int temp_y;
  int temp_x;
  int code = COLLIDE_CAN_MOVE;
  for (int i = 0; i < FIGURE_LENGTH && !code; i++) {
    for (int j = 0; j < FIGURE_WIDTH && !code; j++) {
      if (figure->figureBlock[i][j]) {
        temp_y = figure->corner_y + y + i;
        temp_x = figure->corner_x + x + j;
        if (temp_y >= BACKEND_FIELD_HEIGHT) {
          code = COLLIDE_STICK_FIGURE;
        } else if (temp_x < 0 || temp_x > BACKEND_FIELD_WIDTH - 1) {
          code = COLLIDE_BORDER_COLLISION;
        } else if (gameInfo->field[temp_y][temp_x] && y) {
          code = COLLIDE_STICK_FIGURE;
        } else if (gameInfo->field[temp_y][temp_x]) {
          code = COLLIDE_FIGURE_COLLISION;
        }
      }
    }
  }

  return code;
}

int lineGameOverCheck(GameInfo_t* gameInfo) {
  int code = 0;
  for (int i = 0; i < BACKEND_FIELD_WIDTH; i++) {
    if (gameInfo->field[BACKEND_FIELD_SHIFT][i]) {
      code = COLLIDE_TOP_LINE_COLLISION;
    }
  }
  return code;
}

void calculateLines(GameInfo_t* gameInfo) {
  int lineCounter = 0;
  for (int i = BACKEND_FIELD_SHIFT; i < BACKEND_FIELD_HEIGHT; i++) {
    int isFilled = 1;
    for (int j = 0; j < BACKEND_FIELD_WIDTH; j++) {
      if (!gameInfo->field[i][j]) isFilled = 0;
    }
    if (isFilled) {
      lineCounter++;

      for (int y = i; y > 0; y--) {
        for (int x = 0; x < BACKEND_FIELD_WIDTH; x++)
          gameInfo->field[y][x] = gameInfo->field[y - 1][x];
      }
    }
  }

  switch (lineCounter) {
    case 1:
      gameInfo->score += 100;
      break;
    case 2:
      gameInfo->score += 300;
      break;
    case 3:
      gameInfo->score += 700;
      break;
    case 4:
      gameInfo->score += 1500;
      break;
    default:
      break;
  }
  gameInfo->speed = (gameInfo->score / 600);
  if (gameInfo->speed > 10) {
    gameInfo->speed = 10;
  }
  if (gameInfo->score > gameInfo->high_score) {
    gameInfo->high_score = gameInfo->score;
  }
}

void stickFigure(GameInfo_t* gameInfo, Figure_t* figure) {
  for (int i = 0; i < FIGURE_LENGTH; i++) {
    for (int j = 0; j < FIGURE_WIDTH; j++) {
      if (figure->figureBlock[i][j]) {
        gameInfo->field[figure->corner_y + i][figure->corner_x + j] =
            figure->figureBlock[i][j];
      }
    }
  }
  calculateLines(gameInfo);
}

void dropFigure(GameStruct_t* data) {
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
  if (code == COLLIDE_FIGURE_COLLISION || code == COLLIDE_TOP_LINE_COLLISION) {
    *data->gameState = GStateGameOver;
  }
}

void rotateFigure(Figure_t* figure, const int rotateNum) {
  if (figure->rotateNumeration == 3 && rotateNum > 0)
    figure->rotateNumeration = 0;
  else if (figure->rotateNumeration == 0 && rotateNum < 0)
    figure->rotateNumeration = 3;
  else
    figure->rotateNumeration += rotateNum;

  for (int i = 0; i < FIGURE_LENGTH; i++)
    for (int j = 0; j < FIGURE_WIDTH; j++)
      figure->figureBlock[i][j] = figure->figures[figure->figureNumeration]
                                      ->blocks[figure->rotateNumeration][i][j];
}

void spawnNext(GameInfo_t* gameInfo, Figure_t* figure) {
  figure->nextFigureNumeration = rand() % 7;
  figure->nextRotateNumeration = rand() % 4;

  for (int i = 0; i < FIGURE_LENGTH; ++i) {
    for (int j = 0; j < FIGURE_WIDTH; ++j) {
      gameInfo->next[i][j] = figure->figures[figure->nextFigureNumeration]
                                 ->blocks[figure->nextRotateNumeration][i][j];
    }
  }
}

void spawnFigure(GameInfo_t* gameInfo, Figure_t* figure) {
  figure->corner_x = 3;
  figure->corner_y = 0;
  figure->figureNumeration = figure->nextFigureNumeration;
  figure->rotateNumeration = figure->nextRotateNumeration;
  for (int i = 0; i < FIGURE_LENGTH; i++)
    for (int j = 0; j < FIGURE_WIDTH; j++) {
      figure->figureBlock[i][j] = gameInfo->next[i][j];
    }
}

void newGame(GameInfo_t* gameInfo, Figure_t* figure, clock_t* tickTime) {
  for (int i = 0; i < BACKEND_FIELD_HEIGHT; i++) {
    for (int j = 0; j < BACKEND_FIELD_WIDTH; j++) gameInfo->field[i][j] = 0;
  }
  for (int i = 0; i < FIGURE_LENGTH; i++) {
    for (int j = 0; j < FIGURE_WIDTH; j++) {
      figure->figureBlock[i][j] = 0;
    }
  }
  gameInfo->score = 0;
  gameInfo->pause = PAUSE_OFF;
  gameInfo->speed = 0;
  figure->figureNumeration = 0;
  figure->rotateNumeration = 0;

  spawnNext(gameInfo, figure);
  spawnFigure(gameInfo, figure);
  spawnNext(gameInfo, figure);
  *tickTime = clock();
}

void moveFigure(Figure_t* figure, const UserAction_t action) {
  switch (action) {
    case Left:
      figure->corner_x -= 1;
      break;
    case Right:
      figure->corner_x += 1;
      break;
    case Down:
      figure->corner_y += 1;
      break;
    default:
      break;
  }
}

int collideOnAction(GameInfo_t* gameInfo, Figure_t* figure,
                    const int direction) {
  int code = 5;
  switch (direction) {
    case Left:
      code = collideCheck(gameInfo, figure, 0, -1);
      if (code == COLLIDE_CAN_MOVE) moveFigure(figure, Left);
      break;
    case Right:
      code = collideCheck(gameInfo, figure, 0, 1);
      if (code == COLLIDE_CAN_MOVE) moveFigure(figure, Right);
      break;
    case Down:
      code = collideCheck(gameInfo, figure, 1, 0);
      if (code == COLLIDE_CAN_MOVE) moveFigure(figure, Down);
      break;
    case Action:
      rotateFigure(figure, 1);
      int rotateCode = collideCheck(gameInfo, figure, 0, 0);
      if (rotateCode != COLLIDE_CAN_MOVE) rotateFigure(figure, -1);
      break;
    default:
      break;
  }
  return code;
}

void collideAndMove(GameStruct_t* data, const int direction) {
  int code = collideOnAction(data->gameInfo, data->figure, direction);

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

void updateGameData(GameStruct_t* data) {
  data->gameInfo = getGameInfo();
  data->figure = getFigureInfo();
  data->gameState = getGameState();
}

void updateGameField(GameInfo_t* out, const GameStruct_t* data) {
  if (!out->field) {
    out->field = initField(20, 10);
    out->next = initField(4, 4);
  }

  if (out->field && out->next) {
    out->score = data->gameInfo->score;
    out->pause = data->gameInfo->pause;
    out->speed = data->gameInfo->speed;
    out->high_score = data->gameInfo->high_score;

    updateField(out->field, (const int**)data->gameInfo->field, data->figure);
    updateNextField(out->next, data->gameInfo->next);
  } else {
    out->pause = PAUSE_BACKEND_ALLOCATION_FAILED;
  }
}

void updateField(int** outField, const int** gameField,
                 const Figure_t* figure) {
  for (int i = 0; i < BACKEND_FIELD_HEIGHT - BACKEND_FIELD_SHIFT; i++) {
    for (int j = 0; j < BACKEND_FIELD_WIDTH; j++) {
      outField[i][j] = gameField[i + BACKEND_FIELD_SHIFT][j];
    }
  }

  for (int i = 0; i < FIGURE_LENGTH; i++) {
    for (int j = 0; j < FIGURE_WIDTH; j++) {
      if (figure->figureBlock[i][j] &&
          figure->corner_y + i >= BACKEND_FIELD_SHIFT) {
        outField[figure->corner_y - BACKEND_FIELD_SHIFT + i]
                [figure->corner_x + j] = figure->figureBlock[i][j];
      }
    }
  }
}

void updateNextField(int** outNext, int** gameNext) {
  for (int i = 0; i < FIGURE_LENGTH; i++) {
    for (int j = 0; j < FIGURE_WIDTH; j++) {
      outNext[i][j] = gameNext[i][j];
    }
  }
}

void handleResourceCleanup(GameInfo_t* out, GameStruct_t* data) {
  if (out->pause == PAUSE_ON_EXITGAME) {
    freeField(data->gameInfo->field, BACKEND_FIELD_HEIGHT);
    freeField(data->gameInfo->next, 4);
    freeField(data->figure->figureBlock, 4);
  }
}