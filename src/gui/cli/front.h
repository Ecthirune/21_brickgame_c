#ifndef FRONT_H
#define FRONT_H

#include <ncurses.h>
/**
 * @file front.h
 * @brief функции и сруктура для работы с окнами nCurses
 */

/**
 * @struct Figure_t
 * @brief Структура хранящая дескрипторы окон
 *
 * Содержит массив указателей на дескрипторы окон для облегчения их передачи в
 * функции.
 *
 */
typedef struct WindowsHolder {
  WINDOW* w_mainWindow;
  WINDOW* w_controlsWindow;
  WINDOW* w_boardWindow;
  WINDOW* w_pauseWindow;
} WindowsHolder_t;

/**
 * @brief Функция стартующая ncurses, инициирующая создание окон
 *
 * производит полную инициализацию ncurses, цвета, отключение задержки ввода,
 * отключение курсора, создание необходимых окон для игры
 * @param[in] action Обработанный ввод пользователя
 */
void startWindows();

/**
 * @brief Функция стартующая ncurses, инициирующая создание окон
 *
 * производит полную инициализацию ncurses, цвета, отключение задержки ввода,
 * отключение курсора, создание необходимых окон для игры
 * @param[in] action Обработанный ввод пользователя
 */
int drawChanges();

#endif