# Компилятор и флаги
CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -g
CURSES_FLAG = -lncurses
TESTFLAG = -D DEB

# Название и версия дистрибутива
DIST_NAME = Brickgame
DIST_VERSION = 1.0

# Исходные файлы
BACK_SRC = brick_game/back/back.c \
           brick_game/fsm/input.c \
           brick_game/fsm/fsm.c
FRONT_SRC = gui/cli/front.c
MAIN_SRC = brick_game/tetris.c
DOXYFILE = Doxyfile

# Директории
BACK_DIR = brick_game
FRONT_DIR = gui
TEST_DIR = tests
BUILD_DIR = build
TEST_BUILD_DIR = test_build

# Объектные файлы
BACK_OBJ = $(BACK_SRC:.c=.o)
BACK_OBJ_TEST = $(BACK_SRC:.c=.o.TEST)
FRONT_OBJ = $(FRONT_SRC:.c=.o)
MAIN_OBJ = $(MAIN_SRC:.c=.o)

# Исполняемый файл и библиотеки
EXECUTABLE = binaries/tetris
LIBRARY_BACK = $(BUILD_DIR)/back_lib.a
LIBRARY_BACK_TEST = $(BUILD_DIR)/back_lib.a

# Определение операционной системы
OS := $(shell uname -s)
ifeq ($(OS), Linux)
    ifneq (,$(findstring Microsoft,$(shell uname -r)))
        OPEN := explorer.exe
        HTML_PATH := /mnt/e/projects/21school-main/C7_BrickGame_v1.0-1/src/Documentation/html/index.html
    else
        OPEN := xdg-open
        HTML_PATH := /projects/21school-main/C7_BrickGame_v1.0-1/src/Documentation/html/index.html
    endif
else ifeq ($(OS), Darwin)
    OPEN := open
    HTML_PATH := ~/projects/21school-main/C7_BrickGame_v1.0-1/src/Documentation/html/index.html
endif

# Флаги для тестов
ifeq ($(OS), Darwin)
    CFLAGS_TEST = -lcheck
else
    CFLAGS_TEST = -lpthread -lcheck -lsubunit -lm
endif

# Правила для сборки библиотек
$(LIBRARY_BACK): $(BACK_OBJ)
	mkdir -p $(BUILD_DIR)
	ar rcs $@ $^

$(LIBRARY_BACK_TEST): $(BACK_OBJ_TEST)
	mkdir -p $(BUILD_DIR)
	ar rcs $@ $^

# Правила для компиляции объектных файлов
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

%.o.TEST: %.c
	$(CC) $(CFLAGS) -c $< -o $@ $(TESTFLAG)

# Сборка исполняемого файла
$(EXECUTABLE): $(BACK_OBJ) $(FRONT_OBJ) $(MAIN_OBJ)
	@mkdir -p binaries
	$(CC) $(CFLAGS) -o $@ $(BACK_OBJ) $(FRONT_OBJ) $(MAIN_OBJ) $(CURSES_FLAG)

# Основные цели
.PHONY: all install uninstall clean dvi test gcov_report clang
.DEFAULT_GOAL := all


all: install
	~/.tetris/tetris

install: $(EXECUTABLE)
	@mkdir -p ~/.tetris
	mv $(EXECUTABLE) ~/.tetris/
	@printf "\033[0;33m Game installed in ~/.tetris/ \e[m \n"

uninstall:
	rm -rf ~/.tetris
	@printf "\033[0;33m Game uninstalled \e[m \n"

clean:
	rm -f $(BACK_OBJ) $(FRONT_OBJ) $(MAIN_OBJ) $(LIBRARY_BACK) $(EXECUTABLE) $(BACK_OBJ_TEST)
	rm -rf Documentation/* dist/* tests/*.gcda tests/*.gcno tests/*.o tests/*.out
	rm -rf $(TEST_BUILD_DIR)/* report/* binaries/* *.gcov $(BACK_DIR)/back/*.gcov $(BACK_DIR)/back/*.gcno $(BACK_DIR)/fsm/*.gcno $(BACK_DIR)/fsm/*.gcov score.txt

dvi:
	@mkdir -p Documentation
	doxygen $(DOXYFILE)
	@printf "\033[0;33m Opening Documentation/html/index.html \e[m \n"
	@if [ "$(OS)" = "Linux" ]; then \
		if [ -n "$$(grep -i microsoft /proc/version)" ]; then \
			WIN_PATH=$$(wslpath -w "Documentation/html/index.html"); \
			echo "Converted Windows Path: $$WIN_PATH"; \
			if explorer.exe "$$WIN_PATH" > /dev/null 2>&1; then \
				echo "File opened successfully in Windows Explorer."; \
			else \
				echo "Failed to open file in Windows Explorer."; \
				exit 1; \
			fi; \
		else \
			xdg-open "Documentation/html/index.html"; \
		fi; \
	elif [ "$(OS)" = "Darwin" ]; then \
		open "Documentation/html/index.html"; \
	else \
		echo "Unsupported OS: $(OS)"; \
		exit 1; \
	fi

dist: clean
	@mkdir -p /dist
	@tar -czf "/dist/$(DIST_NAME)-$(DIST_VERSION).tar.gz" $(BACK_DIR) $(FRONT_DIR) $(TEST_DIR) /Doxyfile "/README rus.md" /README.md Makefile README_RUS.md README.md
	@printf "\033[0;33m Distributive placed on /dist/ \e[m \n"

test: $(BACK_OBJ_TEST) $(LIBRARY_BACK_TEST) $(TEST_DIR)/main.c
	$(CC) $(TESTFLAG) $(CFLAGS) $(TEST_DIR)/*.c -o $(TEST_DIR)/test.o -L. $(LIBRARY_BACK) $(CFLAGS_TEST)
	./$(TEST_DIR)/test.o
	rm -rf *.gcov score.txt

gcov_report: $(BACK_OBJ_TEST) $(LIBRARY_BACK_TEST)
	mkdir -p $(TEST_BUILD_DIR)
	@for src in $(BACK_SRC); do \
		$(CC) $(CFLAGS) $(TESTFLAG) -fprofile-arcs -ftest-coverage -c $$src -o $(TEST_BUILD_DIR)/$$(basename $$src .c).o; \
	done
	$(CC) $(CFLAGS) $(TESTFLAG) $(TEST_DIR)/*.c -o $(TEST_BUILD_DIR)/a.o -L$(BUILD_DIR) $(CFLAGS_TEST) $(TEST_BUILD_DIR)/*.o -lgcov
	./$(TEST_BUILD_DIR)/a.o
	gcov -f $(TEST_BUILD_DIR)/*.gcno
	lcov -t "gcov_report" -o $(TEST_BUILD_DIR)/Coverage_Report.info -c -d $(TEST_BUILD_DIR)
	genhtml -o report $(TEST_BUILD_DIR)/Coverage_Report.info
	rm -rf $(TEST_BUILD_DIR)
	rm -rf *.gcov $(BACK_DIR)/back/*.gcov $(BACK_DIR)/back/*.gcno $(BACK_DIR)/fsm/*.gcno $(BACK_DIR)/fsm/*.gcov score.txt
	@printf "\033[0;33m Opening report/index.html \e[m \n"
	@if [ "$(OS)" = "Linux" ]; then \
		if [ -n "$$(grep -i microsoft /proc/version)" ]; then \
			WIN_PATH=$$(wslpath -w "report/index.html"); \
			echo "Converted Windows Path: $$WIN_PATH"; \
			if explorer.exe "$$WIN_PATH" > /dev/null 2>&1; then \
				echo "Report opened successfully in Windows Explorer."; \
			else \
				echo "Failed to open report in Windows Explorer."; \
				exit 1; \
			fi; \
		else \
			xdg-open "report/index.html"; \
		fi; \
	elif [ "$(OS)" = "Darwin" ]; then \
		open "report/index.html"; \
	else \
		echo "Unsupported OS: $(OS)"; \
		exit 1; \
	fi

$(TEST_BUILD_DIR)/%.o: %.c
	mkdir -p $(TEST_BUILD_DIR)
	$(CC) $(CFLAGS) -fprofile-arcs -ftest-coverage -c $< -o $@

# Форматирование кода
SOURCES = $(shell find $(SRC_DIR) -name '*.c' -o -name '*.h')
FORMATTER = clang-format
STYLE = -style=Google

clang:
	@if [ -z "$(SOURCES)" ]; then \
		echo "Нет файлов для форматирования."; \
	else \
		$(FORMATTER) -i $(STYLE) $(SOURCES); \
	fi