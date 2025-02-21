

#include "front.h"

#include <stdlib.h>
#include <threads.h>
#include <time.h>

#include "defines.h"
#include "userInput.h"

/**
 * @file front.c
 * @brief интерфес программы на базе nCurses
 */

/**
 * @brief Функция для создания задержки потоки
 *
 * @param[in] milliseconds длительность задержки в миллисекундах
 */
void sleepMilliseconds(unsigned int milliseconds);

/**
 * @brief Функция создания основного игрового окна и его оформления
 *
 * @param[in] windows_holder ссылка на структуру хранящую дескрипторы окон
 */
void startMainWindow(WindowsHolder* windows_holder);

/**
 * @brief Функция создания окна игрового поля
 *
 * @param[in] windows_holder ссылка на структуру хранящую дескрипторы окон
 */
void startBoardWindow(WindowsHolder* windows_holder);

/**
 * @brief Функция создания информационного окна с горячими клавишами
 *
 * @param[in] windows_holder ссылка на структуру хранящую дескрипторы окон
 */
void startControlWindow(WindowsHolder* windows_holder);

/**
 * @brief Функция создания информационного окна паузы
 *
 * @param[in] windows_holder ссылка на структуру хранящую дескрипторы окон
 */

void startPauseWindow(WindowsHolder* windows_holder);

/**
 * @brief Получает указатель структуру с ссылками на окна
 *
 * Эта функция возвращает статический указатель на переменную,
 * содержащую ссылки на созданные окна.
 *
 * Является псевдо-синглтоном в рамках возможностей языка C.
 * @return Указатель на статическую структуру.
 */
WindowsHolder* getWindowsPtrs();

/**
 * @brief Функция очищающая выделенную память под игровые переменные и удаляющая
 * дескрипторы окон, завершает работу ncurses
 *
 * @param[in] windows_holder ссылка на структуру хранящую дескрипторы окон
 * @param[in] game_info ссылка на структуру с игровыми данными
 */
void endWindows(GameInfo_t* game_info, WindowsHolder* windows_holder);

/**
 * @brief Функция отрисовки игрового поля
 *
 * @param[in] window_ptr ссылка на окно игрового поля
 * @param[in] field ссылка на поле
 * @param[in] y ширина поля
 * @param[in] x длина поля
 */
void drawField(WINDOW* window_ptr, int** field, int y, int x);

/**
 * @brief Функция отрисовки будущей фигуры
 *
 * @param[in] window_ptr ссылка на структуру хранящую дескрипторы окон
 * @param[in] next ссылка на поле следующей фигуры
 * @param[in] y ширина поля
 * @param[in] x длина поля
 */
void drawNext(WINDOW* window_ptr, int** next, int y, int x);

/**
 * @brief Функция отрисовки изменений в параметрах игры (очки, скорость, уровень
 * и т.д.)
 *
 * @param[in] windows_holder ссылка на структуру хранящую дескрипторы окон
 * @param[in] game_info ссылка на структуру с игровыми данными
 */
void drawGameState(WindowsHolder* windows_holder, GameInfo_t* game_info);

/**
 * @brief Функция очистки данных в информационном окне паузы.
 *
 * @param[in] windows_holder ссылка на структуру хранящую дескрипторы окон
 */
void clearPauseText(WindowsHolder* windows_holder);

/**
 * @brief Функция отрисовки данных паузы
 *
 * @param[in] windows_holder ссылка на структуру хранящую дескрипторы окон
 * @param[in] game_info ссылка на структуру с игровыми данными
 */
void drawPauseState(WindowsHolder* windows_holder, GameInfo_t* game_info);

/**
 * @brief Функция определения игрового состояния и паузы
 *
 * Вызывает завершение игры при определенных состояниях
 *
 * @param[in] game_info ссылка на структуру с игровыми данными
 * @param[in] windows_holder ссылка на структуру хранящую дескрипторы окон
 */
int handleExitConditions(GameInfo_t* game_info, WindowsHolder* windows_holder);

/**
 * @brief Функция вызывающая отрисовку всех изменённых данных
 *
 * @param[in] windows_holder ссылка на структуру хранящую дескрипторы окон
 */
int drawChanges();

/**
 * @brief Искусственный тип данных для размера строки
 *
 */
typedef long unsigned int s21_size_t;

/**
 * @brief Функция для определения длины строки
 *
 * @param[in] kStr ссылка на строку
 */
s21_size_t s21_strlen(const char* kStr) {
  s21_size_t length = 0;
  while (*kStr != '\0') {
    kStr++;
    length += 1;
  }
  return length;
}

void sleepMilliseconds(unsigned int milliseconds) {
  clock_t start_time = clock();
  while ((clock() - start_time) * 1000 / CLOCKS_PER_SEC < milliseconds)
    ;
}

void startMainWindow(WindowsHolder* windows_holder) {
  windows_holder->main_window =
      newwin(MAINWINDOW_Y_SIZE, MAINWINDOW_X_SIZE, MAINWINDOW_Y, MAINWINDOW_X);
  box(windows_holder->main_window, 0, 0);
  mvwprintw(windows_holder->main_window, 3,
            MAINWINDOW_X_SIZE - s21_strlen(SCORE_TEXT) - 1, SCORE_TEXT);
  mvwprintw(windows_holder->main_window, 5,
            MAINWINDOW_X_SIZE - s21_strlen(HIGHSCORE_TEXT) - 1, HIGHSCORE_TEXT);
  mvwprintw(windows_holder->main_window, 7,
            MAINWINDOW_X_SIZE - s21_strlen(NEXT_TEXT) - 1, NEXT_TEXT);
  mvwprintw(windows_holder->main_window, 18,
            MAINWINDOW_X_SIZE - s21_strlen(SPEED_TEXT) - 1, SPEED_TEXT);
  refresh();
  wrefresh(windows_holder->main_window);
}

void startBoardWindow(WindowsHolder* windows_holder) {
  windows_holder->board_window = newwin(BOARDWINDOW_Y_SIZE, BOARDWINDOW_X_SIZE,
                                        BOARDWINDOW_Y, BOARDWINDOW_X);
  box(windows_holder->board_window, 0, 0);
  refresh();
  wrefresh(windows_holder->board_window);
}

void startControlWindow(WindowsHolder* windows_holder) {
  windows_holder->controls_window =
      newwin(CONTROLSWINDOW_Y_SIZE, CONTROLSWINDOW_X_SIZE, CONTROLSWINDOW_Y,
             CONTROLSWINDOW_X);
  box(windows_holder->controls_window, 0, 0);
  mvwprintw(windows_holder->controls_window, CONTROL_TEXT_Y, CONTROL_TEXT_X,
            CONTROL_TEXT);
  mvwprintw(windows_holder->controls_window, PAUSE_TEXT_Y, PAUSE_TEXT_X,
            PAUSE_TEXT);
  mvwprintw(windows_holder->controls_window, MOVE_TEXT_Y, MOVE_TEXT_X,
            MOVE_TEXT);
  mvwprintw(windows_holder->controls_window, ROTATE_TEXT_Y, ROTATE_TEXT_X,
            ROTATE_TEXT);
  refresh();
  wrefresh(windows_holder->controls_window);
}

void startPauseWindow(WindowsHolder* windows_holder) {
  windows_holder->pause_window = newwin(PAUSEWINDOW_Y_SIZE, PAUSEWINDOW_X_SIZE,
                                        PAUSEWINDOW_Y, PAUSEWINDOW_X);
  wrefresh(windows_holder->pause_window);
}

WindowsHolder* getWindowsPtrs() {
  static WindowsHolder windows_holder = {};
  return &windows_holder;
}

void startWindows() {
  WindowsHolder* windows_holder = getWindowsPtrs();
  initscr();
  noecho();
  cbreak();
  start_color();
  nodelay(stdscr, TRUE);
  keypad(stdscr, TRUE);
  curs_set(0);
  init_pair(1, COLOR_BLACK, COLOR_RED);
  init_pair(2, COLOR_BLACK, COLOR_GREEN);
  init_pair(3, COLOR_BLACK, COLOR_YELLOW);
  init_pair(4, COLOR_BLACK, COLOR_BLUE);
  init_pair(5, COLOR_BLACK, COLOR_MAGENTA);
  init_pair(6, COLOR_BLACK, COLOR_CYAN);
  init_pair(7, COLOR_BLACK, COLOR_WHITE);
  startMainWindow(windows_holder);
  startBoardWindow(windows_holder);
  startControlWindow(windows_holder);
  startPauseWindow(windows_holder);
  do {
  } while (drawChanges());
}

void endWindows(GameInfo_t* game_info, WindowsHolder* windows_holder) {
  for (int i = 0; i < 4; ++i) {
    free(game_info->next[i]);
  }
  free(game_info->next);
  for (int i = 0; i < 20; i++) {
    free(game_info->field[i]);
  }
  free(game_info->field);
  delwin(windows_holder->board_window);
  delwin(windows_holder->controls_window);
  delwin(windows_holder->main_window);
  delwin(windows_holder->pause_window);
  endwin();
}

void drawField(WINDOW* window_ptr, int** field, int y, int x) {
  for (int i = 0; i < y; i++) {
    for (int j = 0; j < x; j++) {
      if (field[i][j]) {
        wattron(window_ptr, COLOR_PAIR(field[i][j]));
        mvwprintw(window_ptr, i + 1, (j + 1) * 2, "  ");
        wattroff(window_ptr, COLOR_PAIR(field[i][j]));
      } else {
        mvwprintw(window_ptr, i + 1, (j + 1) * 2, "  ");
      }
    }
  }
}

void drawNext(WINDOW* window_ptr, int** next, int y, int x) {
  for (int i = 0; i < y; i++)
    for (int j = 0; j < x; j++)
      if (next[i][j]) {
        wattron(window_ptr, COLOR_PAIR(next[i][j]));
        mvwprintw(window_ptr, 8 + i, 24 + (j + 1) * 2, "  ");
        wattroff(window_ptr, COLOR_PAIR(next[i][j]));
      } else {
        mvwprintw(window_ptr, 8 + i, 24 + (j + 1) * 2, "  ");
      }
}

void drawGameState(WindowsHolder* windows_holder, GameInfo_t* game_info) {
  if (game_info->field != NULL) {
    drawField(windows_holder->board_window, game_info->field, BOARD_SIZE_Y,
              BOARD_SIZE_X);
  }

  mvwprintw(windows_holder->main_window, SCORE_NUMBER_Y, SCORE_NUMBER_X, "%06i",
            game_info->score);
  mvwprintw(windows_holder->main_window, HIGHSCORE_NUMBER_Y, HIGHSCORE_NUMBER_X,
            "%06i", game_info->high_score);
  mvwprintw(windows_holder->main_window, SPEED_NUMBER_Y, SPEED_NUMBER_X, "%06i",
            game_info->speed);

  if (game_info->next != NULL) {
    drawNext(windows_holder->main_window, game_info->next, NEXT_FIGURE_Y,
             NEXT_FIGURE_X);
  }

  wrefresh(windows_holder->board_window);
  wrefresh(windows_holder->main_window);
}

void clearPauseText(WindowsHolder* windows_holder) {
  for (int i = 0; i < (int)s21_strlen(PAUSE_ON_TEXT); i++) {
    mvwaddch(windows_holder->pause_window, PAUSE_ON_Y, PAUSE_ON_X + i, ' ');
  }
  for (int i = 0; i < (int)s21_strlen(CONTINUE_BUTTON_TEXT); i++) {
    mvwaddch(windows_holder->pause_window, CONTINUE_TEXT_Y, CONTINUE_TEXT_X + i,
             ' ');
  }
}

void drawPauseState(WindowsHolder* windows_holder, GameInfo_t* game_info) {
  box(windows_holder->pause_window, 0, 0);

  switch (game_info->pause) {
    case 1:
      mvwprintw(windows_holder->pause_window, PAUSE_TITLE_X, PAUSE_TITLE_Y,
                PAUSE_TITLE_TEXT);
      break;
    case 2:
      mvwprintw(windows_holder->pause_window, PAUSE_ON_Y, PAUSE_ON_X,
                PAUSE_ON_TEXT);
      mvwprintw(windows_holder->pause_window, CONTINUE_TEXT_Y, CONTINUE_TEXT_X,
                CONTINUE_BUTTON_TEXT);
      break;
    case 3:
      clearPauseText(windows_holder);
      mvwprintw(windows_holder->pause_window, PAUSE_ON_Y, PAUSE_ON_X,
                GAMEOVER_TEXT);
      break;
  }

  mvwprintw(windows_holder->pause_window, NEW_GAME_TEXT_Y, NEW_GAME_TEXT_X,
            NEW_GAME_BUTTON_TEXT);
  mvwprintw(windows_holder->pause_window, QUIT_GAME_TEXT_Y, QUIT_GAME_TEXT_X,
            QUIT_GAME_BUTTON_TEXT);
  wrefresh(windows_holder->pause_window);
}

int handleExitConditions(GameInfo_t* game_info, WindowsHolder* windows_holder) {
  int code = 1;
  if (game_info->pause == PAUSE_ON_EXITGAME ||
      game_info->pause == PAUSE_BACKEND_ALLOCATION_FAILED ||
      game_info->pause == PAUSE_FRONTEND_ALLOCATION_FAILED) {
    endWindows(game_info, windows_holder);
    code = 0;
  }
  return code;
}

int drawChanges() {
  WindowsHolder* windows_holder = getWindowsPtrs();
  userInput(getButton(getch()), false);
  GameInfo_t game_info = updateCurrentState();

  if (game_info.pause == PAUSE_OFF) {
    drawGameState(windows_holder, &game_info);
  } else if (game_info.pause != PAUSE_ON_EXITGAME) {
    drawPauseState(windows_holder, &game_info);
  }

  int code = handleExitConditions(&game_info, windows_holder);
  sleepMilliseconds(16);  // 60 fps
  return code;
}
