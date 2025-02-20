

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
 * @brief Искусственный тип данных для размера строки
 *
 */
typedef long unsigned int s21_size_t;

/**
 * @brief Функция для определения длины строки
 *
 * @param[in] str ссылка на строку
 */
s21_size_t s21_strlen(const char* str) {
  s21_size_t length = 0;
  while (*str != '\0') {
    str++;
    length += 1;
  }
  return length;
}

/**
 * @brief Функция для создания задержки потоки
 *
 * @param[in] milliseconds длительность задержки в миллисекундах
 */
void sleepMilliseconds(unsigned int milliseconds) {
  clock_t start_time = clock();
  while ((clock() - start_time) * 1000 / CLOCKS_PER_SEC < milliseconds)
    ;
}

/**
 * @brief Функция создания основного игрового окна и его оформления
 *
 * @param[in] t_windowsHolder ссылка на структуру хранящую дескрипторы окон
 */
void mainWindow(WindowsHolder_t* t_windowsHolder) {
  t_windowsHolder->w_mainWindow =
      newwin(MAINWINDOW_Y_SIZE, MAINWINDOW_X_SIZE, MAINWINDOW_Y, MAINWINDOW_X);
  box(t_windowsHolder->w_mainWindow, 0, 0);
  mvwprintw(t_windowsHolder->w_mainWindow, 3,
            MAINWINDOW_X_SIZE - s21_strlen(SCORE_TEXT) - 1, SCORE_TEXT);
  mvwprintw(t_windowsHolder->w_mainWindow, 5,
            MAINWINDOW_X_SIZE - s21_strlen(HIGHSCORE_TEXT) - 1, HIGHSCORE_TEXT);
  mvwprintw(t_windowsHolder->w_mainWindow, 7,
            MAINWINDOW_X_SIZE - s21_strlen(NEXT_TEXT) - 1, NEXT_TEXT);
  mvwprintw(t_windowsHolder->w_mainWindow, 18,
            MAINWINDOW_X_SIZE - s21_strlen(SPEED_TEXT) - 1, SPEED_TEXT);
  refresh();
  wrefresh(t_windowsHolder->w_mainWindow);
}

/**
 * @brief Функция создания окна игрового поля
 *
 * @param[in] t_windowsHolder ссылка на структуру хранящую дескрипторы окон
 */
void boardWindow(WindowsHolder_t* t_windowsHolder) {
  t_windowsHolder->w_boardWindow = newwin(
      BOARDWINDOW_Y_SIZE, BOARDWINDOW_X_SIZE, BOARDWINDOW_Y, BOARDWINDOW_X);
  box(t_windowsHolder->w_boardWindow, 0, 0);
  refresh();
  wrefresh(t_windowsHolder->w_boardWindow);
}

/**
 * @brief Функция создания информационного окна с горячими клавишами
 *
 * @param[in] t_windowsHolder ссылка на структуру хранящую дескрипторы окон
 */
void controlsWindow(WindowsHolder_t* t_windowsHolder) {
  t_windowsHolder->w_controlsWindow =
      newwin(CONTROLSWINDOW_Y_SIZE, CONTROLSWINDOW_X_SIZE, CONTROLSWINDOW_Y,
             CONTROLSWINDOW_X);
  box(t_windowsHolder->w_controlsWindow, 0, 0);
  mvwprintw(t_windowsHolder->w_controlsWindow, CONTROL_TEXT_Y, CONTROL_TEXT_X,
            CONTROL_TEXT);
  mvwprintw(t_windowsHolder->w_controlsWindow, PAUSE_TEXT_Y, PAUSE_TEXT_X,
            PAUSE_TEXT);
  mvwprintw(t_windowsHolder->w_controlsWindow, MOVE_TEXT_Y, MOVE_TEXT_X,
            MOVE_TEXT);
  mvwprintw(t_windowsHolder->w_controlsWindow, ROTATE_TEXT_Y, ROTATE_TEXT_X,
            ROTATE_TEXT);
  refresh();
  wrefresh(t_windowsHolder->w_controlsWindow);
}

/**
 * @brief Функция создания информационного окна паузы
 *
 * @param[in] t_windowsHolder ссылка на структуру хранящую дескрипторы окон
 */

void pauseWindow(WindowsHolder_t* t_windowsHolder) {
  t_windowsHolder->w_pauseWindow = newwin(
      PAUSEWINDOW_Y_SIZE, PAUSEWINDOW_X_SIZE, PAUSEWINDOW_Y, PAUSEWINDOW_X);
  wrefresh(t_windowsHolder->w_pauseWindow);
}

/**
 * @brief Получает указатель структуру с ссылками на окна
 *
 * Эта функция возвращает статический указатель на переменную,
 * содержащую ссылки на созданные окна.
 *
 * Является псевдо-синглтоном в рамках возможностей языка C.
 * @return Указатель на статическую структуру.
 */
WindowsHolder_t* getWindowsPtrs() {
  static WindowsHolder_t windowsHolder = {};
  return &windowsHolder;
}

void startWindows() {
  WindowsHolder_t* windowsHolder = getWindowsPtrs();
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
  mainWindow(windowsHolder);
  boardWindow(windowsHolder);
  controlsWindow(windowsHolder);
  pauseWindow(windowsHolder);
  do {
  } while (drawChanges());
}

/**
 * @brief Функция очищающая выделенную память под игровые переменные и удаляющая
 * дескрипторы окон, завершает работу ncurses
 *
 * @param[in] t_windowsHolder ссылка на структуру хранящую дескрипторы окон
 * @param[in] gameInfo ссылка на структуру с игровыми данными
 */

void endWindows(GameInfo_t* gameInfo, WindowsHolder_t* t_windowsHolder) {
  for (int i = 0; i < 4; ++i) {
    free(gameInfo->next[i]);
  }
  free(gameInfo->next);
  for (int i = 0; i < 20; i++) {
    free(gameInfo->field[i]);
  }
  free(gameInfo->field);
  delwin(t_windowsHolder->w_boardWindow);
  delwin(t_windowsHolder->w_controlsWindow);
  delwin(t_windowsHolder->w_mainWindow);
  delwin(t_windowsHolder->w_pauseWindow);
  endwin();
}

/**
 * @brief Функция отрисовки игрового поля
 *
 * @param[in] window_ptr ссылка на окно игрового поля
 * @param[in] field ссылка на поле
 * @param[in] y ширина поля
 * @param[in] x длина поля
 */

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

/**
 * @brief Функция отрисовки будущей фигуры
 *
 * @param[in] window_ptr ссылка на структуру хранящую дескрипторы окон
 * @param[in] next ссылка на поле следующей фигуры
 * @param[in] y ширина поля
 * @param[in] x длина поля
 */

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

/**
 * @brief Функция отрисовки изменений в параметрах игры (очки, скорость, уровень
 * и т.д.)
 *
 * @param[in] t_windowsHolder ссылка на структуру хранящую дескрипторы окон
 * @param[in] gameInfo ссылка на структуру с игровыми данными
 */

void drawGameState(WindowsHolder_t* t_windowsHolder, GameInfo_t* gameInfo) {
  if (gameInfo->field != NULL) {
    drawField(t_windowsHolder->w_boardWindow, gameInfo->field, BOARD_SIZE_Y,
              BOARD_SIZE_X);
  }

  mvwprintw(t_windowsHolder->w_mainWindow, SCORE_NUMBER_Y, SCORE_NUMBER_X,
            "%06i", gameInfo->score);
  mvwprintw(t_windowsHolder->w_mainWindow, HIGHSCORE_NUMBER_Y,
            HIGHSCORE_NUMBER_X, "%06i", gameInfo->high_score);
  mvwprintw(t_windowsHolder->w_mainWindow, SPEED_NUMBER_Y, SPEED_NUMBER_X,
            "%06i", gameInfo->speed);

  if (gameInfo->next != NULL) {
    drawNext(t_windowsHolder->w_mainWindow, gameInfo->next, NEXT_FIGURE_Y,
             NEXT_FIGURE_X);
  }

  wrefresh(t_windowsHolder->w_boardWindow);
  wrefresh(t_windowsHolder->w_mainWindow);
}

/**
 * @brief Функция очистки данных в информационном окне паузы.
 *
 * @param[in] t_windowsHolder ссылка на структуру хранящую дескрипторы окон
 */

void clearPauseText(WindowsHolder_t* t_windowsHolder) {
  for (int i = 0; i < (int)s21_strlen(PAUSE_ON_TEXT); i++) {
    mvwaddch(t_windowsHolder->w_pauseWindow, PAUSE_ON_Y, PAUSE_ON_X + i, ' ');
  }
  for (int i = 0; i < (int)s21_strlen(CONTINUE_BUTTON_TEXT); i++) {
    mvwaddch(t_windowsHolder->w_pauseWindow, CONTINUE_TEXT_Y,
             CONTINUE_TEXT_X + i, ' ');
  }
}

/**
 * @brief Функция отрисовки данных паузы
 *
 * @param[in] t_windowsHolder ссылка на структуру хранящую дескрипторы окон
 * @param[in] gameInfo ссылка на структуру с игровыми данными
 */

void drawPauseState(WindowsHolder_t* t_windowsHolder, GameInfo_t* gameInfo) {
  box(t_windowsHolder->w_pauseWindow, 0, 0);

  switch (gameInfo->pause) {
    case 1:
      mvwprintw(t_windowsHolder->w_pauseWindow, PAUSE_TITLE_X, PAUSE_TITLE_Y,
                PAUSE_TITLE_TEXT);
      break;
    case 2:
      mvwprintw(t_windowsHolder->w_pauseWindow, PAUSE_ON_Y, PAUSE_ON_X,
                PAUSE_ON_TEXT);
      mvwprintw(t_windowsHolder->w_pauseWindow, CONTINUE_TEXT_Y,
                CONTINUE_TEXT_X, CONTINUE_BUTTON_TEXT);
      break;
    case 3:
      clearPauseText(t_windowsHolder);
      mvwprintw(t_windowsHolder->w_pauseWindow, PAUSE_ON_Y, PAUSE_ON_X,
                GAMEOVER_TEXT);
      break;
  }

  mvwprintw(t_windowsHolder->w_pauseWindow, NEW_GAME_TEXT_Y, NEW_GAME_TEXT_X,
            NEW_GAME_BUTTON_TEXT);
  mvwprintw(t_windowsHolder->w_pauseWindow, QUIT_GAME_TEXT_Y, QUIT_GAME_TEXT_X,
            QUIT_GAME_BUTTON_TEXT);
  wrefresh(t_windowsHolder->w_pauseWindow);
}

/**
 * @brief Функция определения игрового состояния и паузы
 *
 * Вызывает завершение игры при определенных состояниях
 *
 * @param[in] gameInfo ссылка на структуру с игровыми данными
 * @param[in] t_windowsHolder ссылка на структуру хранящую дескрипторы окон
 */

int handleExitConditions(GameInfo_t* gameInfo,
                         WindowsHolder_t* t_windowsHolder) {
  int code = 1;
  if (gameInfo->pause == PAUSE_ON_EXITGAME ||
      gameInfo->pause == PAUSE_BACKEND_ALLOCATION_FAILED ||
      gameInfo->pause == PAUSE_FRONTEND_ALLOCATION_FAILED) {
    endWindows(gameInfo, t_windowsHolder);
    code = 0;
  }
  return code;
}

/**
 * @brief Функция вызывающая отрисовку всех изменённых данных
 *
 * @param[in] t_windowsHolder ссылка на структуру хранящую дескрипторы окон
 */

int drawChanges() {
  WindowsHolder_t* windowsHolder = getWindowsPtrs();
  userInput(getButton(getch()), false);
  GameInfo_t gameInfo = updateCurrentState();

  if (gameInfo.pause == PAUSE_OFF) {
    drawGameState(windowsHolder, &gameInfo);
  } else if (gameInfo.pause != PAUSE_ON_EXITGAME) {
    drawPauseState(windowsHolder, &gameInfo);
  }

  int code = handleExitConditions(&gameInfo, windowsHolder);
  sleepMilliseconds(16);  // 60 fps
  return code;
}
