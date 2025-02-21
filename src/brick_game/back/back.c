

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

Figures* getFigureInfo() {
  //! статическая переменная, используемая для хранения ссылок на фигуры
  //! тетромино и активной фигуры
  static Figures current_figure = {};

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

  if (!current_figure.figure_block) {
    for (int i = 0; i < MAX_FIGURES; i++) {
      current_figure.figures[i] = &figures[i];
    }

    current_figure.figure_block = initField(FIGURE_LENGTH, FIGURE_WIDTH);
    current_figure.corner_x = 0;
    current_figure.corner_y = 0;
    current_figure.figure_numeration = 0;
    current_figure.rotate_numeration = 0;
  }
  return &current_figure;
}

int** initField(const int kHeight, const int kWidth) {
  int code = 1;
  int** board = (int**)malloc(kHeight * sizeof(int*));
  if (board == NULL) {
    code = 0;  // LCOV_EXCL_LINE
  }
  if (code)
    for (int i = 0; i < kHeight && code; ++i) {
      board[i] = (int*)malloc(kWidth * sizeof(int));
      if (board[i] == NULL) {
        for (int j = 0; j < i; ++j) {  // LCOV_EXCL_LINE
          free(board[j]);              // LCOV_EXCL_LINE
        }
        free(board);  // LCOV_EXCL_LINE
        code = 0;     // LCOV_EXCL_LINE
      }
    }

  if (code)
    for (int i = 0; i < kHeight; i++) {
      for (int j = 0; j < kWidth; j++) {
        board[i][j] = 0;
      }
    }

  if (!code) {
    board = NULL;  // LCOV_EXCL_LINE
  }
  return board;
}

void freeField(int** field, const int kHeight) {
  if (field == NULL) return;
  for (int i = 0; i < kHeight; ++i) {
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

void saveHighScore(const int kHigh_score) {
  int code = FILE_OPEN_SUCCES;
  FILE* file = fopen("score.txt", "w");
  if (file == NULL) {
    code = FILE_OPEN_FAIL;
  }

  if (code == FILE_OPEN_SUCCES) {
    fprintf(file, "%d\n", kHigh_score);
    fclose(file);
  }
}

int collideCheck(const GameInfo_t* const kGame_info,
                 const Figures* const kFigure, const int k_Y, const int k_X) {
  int temp_y;
  int temp_x;
  int code = COLLIDE_CAN_MOVE;
  for (int i = 0; i < FIGURE_LENGTH && !code; i++) {
    for (int j = 0; j < FIGURE_WIDTH && !code; j++) {
      if (kFigure->figure_block[i][j]) {
        temp_y = kFigure->corner_y + k_Y + i;
        temp_x = kFigure->corner_x + k_X + j;
        if (temp_y >= BACKEND_FIELD_HEIGHT) {
          code = COLLIDE_STICK_FIGURE;
        } else if (temp_x < 0 || temp_x > BACKEND_FIELD_WIDTH - 1) {
          code = COLLIDE_BORDER_COLLISION;
        } else if (kGame_info->field[temp_y][temp_x] && k_Y) {
          code = COLLIDE_STICK_FIGURE;
        } else if (kGame_info->field[temp_y][temp_x]) {
          code = COLLIDE_FIGURE_COLLISION;
        }
      }
    }
  }

  return code;
}

int lineGameOverCheck(const GameInfo_t* const kGame_info) {
  int code = 0;
  for (int i = 0; i < BACKEND_FIELD_WIDTH; i++) {
    if (kGame_info->field[BACKEND_FIELD_SHIFT][i]) {
      code = COLLIDE_TOP_LINE_COLLISION;
    }
  }
  return code;
}

void calculateLines(GameInfo_t* game_info) {
  int lineCounter = 0;
  for (int i = BACKEND_FIELD_SHIFT; i < BACKEND_FIELD_HEIGHT; i++) {
    int isFilled = 1;
    for (int j = 0; j < BACKEND_FIELD_WIDTH; j++) {
      if (!game_info->field[i][j]) isFilled = 0;
    }
    if (isFilled) {
      lineCounter++;

      for (int y = i; y > 0; y--) {
        for (int x = 0; x < BACKEND_FIELD_WIDTH; x++)
          game_info->field[y][x] = game_info->field[y - 1][x];
      }
    }
  }

  switch (lineCounter) {
    case 1:
      game_info->score += 100;
      break;
    case 2:
      game_info->score += 300;
      break;
    case 3:
      game_info->score += 700;
      break;
    case 4:
      game_info->score += 1500;
      break;
    default:
      break;
  }
  game_info->speed = (game_info->score / 600);
  if (game_info->speed > 10) {
    game_info->speed = 10;
  }
  if (game_info->score > game_info->high_score) {
    game_info->high_score = game_info->score;
  }
}

void stickFigure(GameInfo_t* game_info, const Figures* const kFigure) {
  for (int i = 0; i < FIGURE_LENGTH; i++) {
    for (int j = 0; j < FIGURE_WIDTH; j++) {
      if (kFigure->figure_block[i][j]) {
        game_info->field[kFigure->corner_y + i][kFigure->corner_x + j] =
            kFigure->figure_block[i][j];
      }
    }
  }
  calculateLines(game_info);
}

void dropFigure(GameStruct* data) {
  int code = 5;
  do {
    code = collideCheck(data->game_info, data->figure, 1, 0);
    if (code == COLLIDE_CAN_MOVE) moveFigure(data->figure, Down);
  } while (code == COLLIDE_CAN_MOVE);
  stickFigure(data->game_info, data->figure);
  code = lineGameOverCheck(data->game_info);
  if (code != COLLIDE_TOP_LINE_COLLISION) {
    spawnFigure(data->game_info, data->figure);
    spawnNext(data->game_info, data->figure);
    code = collideCheck(data->game_info, data->figure, 0, 0);
  }
  if (code == COLLIDE_FIGURE_COLLISION || code == COLLIDE_TOP_LINE_COLLISION) {
    *data->game_state = G_STATE_GAME_OVER;
  }
}

void rotateFigure(Figures* figure, const int kRotate_num) {
  if (figure->rotate_numeration == 3 && kRotate_num > 0)
    figure->rotate_numeration = 0;
  else if (figure->rotate_numeration == 0 && kRotate_num < 0)
    figure->rotate_numeration = 3;
  else
    figure->rotate_numeration += kRotate_num;

  for (int i = 0; i < FIGURE_LENGTH; i++)
    for (int j = 0; j < FIGURE_WIDTH; j++)
      figure->figure_block[i][j] =
          figure->figures[figure->figure_numeration]
              ->blocks[figure->rotate_numeration][i][j];
}

void spawnNext(GameInfo_t* game_info, Figures* figure) {
  figure->next_figure_numeration = rand() % 7;
  figure->next_rotate_numeration = rand() % 4;

  for (int i = 0; i < FIGURE_LENGTH; ++i) {
    for (int j = 0; j < FIGURE_WIDTH; ++j) {
      game_info->next[i][j] =
          figure->figures[figure->next_figure_numeration]
              ->blocks[figure->next_rotate_numeration][i][j];
    }
  }
}

void spawnFigure(const GameInfo_t* const kGame_info, Figures* figure) {
  figure->corner_x = 3;
  figure->corner_y = 0;
  figure->figure_numeration = figure->next_figure_numeration;
  figure->rotate_numeration = figure->next_rotate_numeration;
  for (int i = 0; i < FIGURE_LENGTH; i++)
    for (int j = 0; j < FIGURE_WIDTH; j++) {
      figure->figure_block[i][j] = kGame_info->next[i][j];
    }
}

void newGame(GameInfo_t* game_info, Figures* figure, clock_t* tick_time) {
  for (int i = 0; i < BACKEND_FIELD_HEIGHT; i++) {
    for (int j = 0; j < BACKEND_FIELD_WIDTH; j++) game_info->field[i][j] = 0;
  }
  for (int i = 0; i < FIGURE_LENGTH; i++) {
    for (int j = 0; j < FIGURE_WIDTH; j++) {
      figure->figure_block[i][j] = 0;
    }
  }
  game_info->score = 0;
  game_info->pause = PAUSE_OFF;
  game_info->speed = 0;
  figure->figure_numeration = 0;
  figure->rotate_numeration = 0;

  spawnNext(game_info, figure);
  spawnFigure(game_info, figure);
  spawnNext(game_info, figure);
  *tick_time = clock();
}

void moveFigure(Figures* figure, const UserAction_t kAction) {
  switch (kAction) {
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

int collideOnAction(const GameInfo_t* const kGame_info, Figures* figure,
                    const int kDirection) {
  int code = 5;
  switch (kDirection) {
    case Left:
      code = collideCheck(kGame_info, figure, 0, -1);
      if (code == COLLIDE_CAN_MOVE) moveFigure(figure, Left);
      break;
    case Right:
      code = collideCheck(kGame_info, figure, 0, 1);
      if (code == COLLIDE_CAN_MOVE) moveFigure(figure, Right);
      break;
    case Down:
      code = collideCheck(kGame_info, figure, 1, 0);
      if (code == COLLIDE_CAN_MOVE) moveFigure(figure, Down);
      break;
    case Action:
      rotateFigure(figure, 1);
      int rotateCode = collideCheck(kGame_info, figure, 0, 0);
      if (rotateCode != COLLIDE_CAN_MOVE) rotateFigure(figure, -1);
      break;
    default:
      break;
  }
  return code;
}

void collideAndMove(GameStruct* data, const int kDirection) {
  int code = collideOnAction(data->game_info, data->figure, kDirection);

  if (code == COLLIDE_STICK_FIGURE) {
    stickFigure(data->game_info, data->figure);
    code = lineGameOverCheck(data->game_info);

    if (code != COLLIDE_TOP_LINE_COLLISION) {
      spawnFigure(data->game_info, data->figure);
      spawnNext(data->game_info, data->figure);
      code = collideCheck(data->game_info, data->figure, 0, 0);
    }
    if (code == COLLIDE_FIGURE_COLLISION ||
        code == COLLIDE_TOP_LINE_COLLISION) {
      *data->game_state = G_STATE_GAME_OVER;
    }
  }
}

void updateGameData(GameStruct* data) {
  data->game_info = getGameInfo();
  data->figure = getFigureInfo();
  data->game_state = getGameState();
}

void updateGameField(GameInfo_t* out, const GameStruct* const kData) {
  if (!out->field) {
    out->field = initField(20, 10);
    out->next = initField(4, 4);
  }

  if (out->field && out->next) {
    out->score = kData->game_info->score;
    out->pause = kData->game_info->pause;
    out->speed = kData->game_info->speed;
    out->high_score = kData->game_info->high_score;

    updateField(out->field, (const int**)kData->game_info->field,
                kData->figure);
    updateNextField(out->next, (const int** const)kData->game_info->next);
  } else {
    out->pause = PAUSE_BACKEND_ALLOCATION_FAILED;
  }
}

void updateField(int** outField, const int** const kGameField,
                 const Figures* const kFigure) {
  for (int i = 0; i < BACKEND_FIELD_HEIGHT - BACKEND_FIELD_SHIFT; i++) {
    for (int j = 0; j < BACKEND_FIELD_WIDTH; j++) {
      outField[i][j] = kGameField[i + BACKEND_FIELD_SHIFT][j];
    }
  }

  for (int i = 0; i < FIGURE_LENGTH; i++) {
    for (int j = 0; j < FIGURE_WIDTH; j++) {
      if (kFigure->figure_block[i][j] &&
          kFigure->corner_y + i >= BACKEND_FIELD_SHIFT) {
        outField[kFigure->corner_y - BACKEND_FIELD_SHIFT + i]
                [kFigure->corner_x + j] = kFigure->figure_block[i][j];
      }
    }
  }
}

void updateNextField(int** outNext, const int** const kGameNext) {
  for (int i = 0; i < FIGURE_LENGTH; i++) {
    for (int j = 0; j < FIGURE_WIDTH; j++) {
      outNext[i][j] = kGameNext[i][j];
    }
  }
}

void handleResourceCleanup(GameInfo_t* out, GameStruct* data) {
  if (out->pause == PAUSE_ON_EXITGAME) {
    freeField(data->game_info->field, BACKEND_FIELD_HEIGHT);
    freeField(data->game_info->next, 4);
    freeField(data->figure->figure_block, 4);
  }
}