# Brick Game

### About project
My own implementation of BrickGame (e.g. Tetris) with console-Gui based on Ncurses, written on C language.

### Tetris interface description
Interface splitted to two zones: board-game zone(10x20) with side-info, and info window with controls hints.

## Tetris

### About project
Project build based on two libraries: backend library which control full game logic and interpretate user input, and console gui based on Ncurses, which translate user input into backend.

### Gameplay
Game functions:
- Rotate figure
- Spawn figure
- Spawn next figure
- Horizontal and vertical (only downside) moving of figures
- Acceleration of figure's fall
- Stick figure on reaching downside (border or already stopped figures)
- Clearing filled lines
- Score calculation based on amount of cleared lines
- End game when new figure spawn colliding with already existing figures on field
- Game pause

## Preview
![image](./Materials/gameplay.gif)

## Game logic
![image](./Materials/Block-diagramm.jpg)

### Make targets
```
make install
```
After this executable file named 'tetris' will appear in .tetris folder in user's home directory

#### Doxygen documentation
```
make dvi
```
After this documentation file named 'index.html' will appear in src/documentation/html folder
#### Tests
```
make test
```
Run tests, get report in console
#### Test report
```
make gcov_report
```
Run tests, get report in browser, file located in src/report/index.html
#### Clean
```
make clean
```
Clean whole project from temp/executable/documentation/report files

#### Distributive
```
make dist
```
Create exportable full project's archive in src/dist
#### Uninstall
```
make uninstall
```
Remove binary file & folder from user's home directory
#### Clang
```
make clang
```
Clang-formatting whole project

#### Dependencies
Ncurses graphic lib:
```
sudo apt-get  install ncurses
```
#### Doxygen - documentation
Doxygen
```
sudo apt-get install doxygen
sudo apt-get install graphviz
```
### Tests
```
sudo apt-get install check
sudo apt-get install lcov
```

## Developer
- S21: Juneluya, Git: [ecthirune](https://github.com/Ecthirune)
