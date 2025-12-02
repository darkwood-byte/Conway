#ifndef CONFIG_H
#define CONFIG_H

/* Window and Grid Configuration */
#define WINDOW_WIDTH 896
#define WINDOW_HEIGHT 896
#define WIDTH WINDOW_WIDTH
#define HEIGHT WINDOW_HEIGHT
#define SCREEN_WIDTH WINDOW_WIDTH
#define SCREEN_HEIGHT WINDOW_HEIGHT
#define CUBE_SIZE 16
#define GRID_WIDTH (WINDOW_WIDTH / CUBE_SIZE)
#define GRID_HEIGHT (WINDOW_HEIGHT / CUBE_SIZE)
#define BUFFER_SIZE ((GRID_WIDTH * GRID_HEIGHT) / 8)
#define UI_HEIGHT 100
#define CELL_SIZE CUBE_SIZE

/* Timeout and Limits */
#define BUTTON_TIMEOUT 100
#define SPRITE_TIMEOUT 100

/* Sprite IDs - Primitieven */
#define SPRITE_CUBE 0
#define SPRITE_FRAME 1
#define SPRITE_RESTART 2
#define SPRITE_RESTART_PRESSED 3
#define SPRITE_X1 4
#define SPRITE_X1_PRESSED 5
#define SPRITE_X5 6
#define SPRITE_X5_PRESSED 7
#define SPRITE_X10 8
#define SPRITE_X10_PRESSED 9
#define SPRITE_SELECT 10
#define SPRITE_START 11
#define SPRITE_START_PRESSED 12
#define SPRITE_PAUSE 13
#define SPRITE_PAUSE_PRESSED 14
#define SPRITE_CLEAR 15
#define SPRITE_CLEAR_PRESSED 16

/* Button Layout - Y Positions */
#define BUTTON_Y_POS 921
#define BUTTON_SIZE 50
#define SELECT_Y_POS 975

/* Button Layout - X Positions */
#define RESTART_X 50
#define X1_X 200
#define X5_X 300
#define X10_X 400
#define SELECT_X10_OFFSET 10
#define START_X 550
#define CLEAR_X 650

/* Speed Settings - Snelheid van de pomp */
#define SPEED_X1 1
#define SPEED_X5 5
#define SPEED_X10 10
#define SPEED_DIVISOR 4.0

/* Bit Operations */
#define BITS_PER_BYTE 8
#define MAX_BIT_INDEX 7

/* Conway's Game of Life Rules - Verwarmingsregels */
#define CONWAY_UNDERPOPULATION 2
#define CONWAY_OVERPOPULATION 3
#define CONWAY_REPRODUCTION 3

/* Color Values */
#define COLOR_WHITE 255
#define COLOR_ALPHA_OPAQUE SDL_ALPHA_OPAQUE_FLOAT

#endif /* CONFIG_H */