#ifndef BACK_DEFINES_H
#define BACK_DEFINES_H

/**
 * @file defines.h
 * @brief Различные макросы FSM и бэкенда
 */

//! Макрос определения высоты поля
#define BACKEND_FIELD_HEIGHT 23
//! Макрос определяющий разницу высоты игрового поля от отображаемого
#define BACKEND_FIELD_SHIFT 3
//! Макрос определения ширины поля
#define BACKEND_FIELD_WIDTH 10
//! Макрос определения статуса открытия файла (успех)
#define FILE_OPEN_SUCCES 0
//! Макрос определения статуса открытия файла(не успех)
#define FILE_OPEN_FAIL 1
//! Макрос определения возможности смещения фигуры (успех)
#define COLLIDE_CAN_MOVE 0
//! Макрос определения возможности смещения фигуры (требуется закрепление
//! фигуры)
#define COLLIDE_STICK_FIGURE 1
//! Макрос определения возможности смещения фигуры (столкновение с стенкой)
#define COLLIDE_BORDER_COLLISION 2
//! Макрос определения возможности смещения фигуры (столкновение с другой
//! фигурой)
#define COLLIDE_FIGURE_COLLISION 3
//! Макрос определения коллизии на верхней линии поля
#define COLLIDE_TOP_LINE_COLLISION 4
//! Макрос для определения длины выделенного поля под фигуру
#define FIGURE_LENGTH 4
//! Макрос для определения ширины выделенного поля под фигуру
#define FIGURE_WIDTH 4
//! Макрос для определения максимального количества ротаций на одну фигуру
#define MAX_ROTATIONS 4
//! Макрос для определения максимального количества фигур
#define MAX_FIGURES 7

#endif  // BACK_DEFINES_H
