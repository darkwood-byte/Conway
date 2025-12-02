#include "ui.h"
#include "game.h"
#include <stdlib.h>

/* Forward declarations for button callbacks */
static void restart_callback(wko_state *state);
static void clear_callback(wko_state *state);
static void x1_callback(wko_state *state);
static void x5_callback(wko_state *state);
static void x10_callback(wko_state *state);
static void pause_callback(wko_state *state);

/* Button Callbacks */
static void restart_callback(wko_state *state) {
    wko_restart(state);
}

static void clear_callback(wko_state *state) {
    wko_clear(state);
}

static void x1_callback(wko_state *state) {
    set_pump_speed_x1(state);
}

static void x5_callback(wko_state *state) {
    set_pump_speed_x5(state);
}

static void x10_callback(wko_state *state) {
    set_pump_speed_x10(state);
}

static void pause_callback(wko_state *state) {
    toggle_pump(state);
}

/* Dashboard Init - Initialize UI (sprites and buttons) */
void dashboard_init(wko_state *state) {
    /* Load all primitieven */
    call_primitieven(state);
    
    /* Initialize all buttons */
    init_button(state, RESTART_X, BUTTON_Y_POS, BUTTON_SIZE, BUTTON_SIZE, restart_callback);
    init_button(state, X1_X, BUTTON_Y_POS, BUTTON_SIZE, BUTTON_SIZE, x1_callback);
    init_button(state, X5_X, BUTTON_Y_POS, BUTTON_SIZE, BUTTON_SIZE, x5_callback);
    init_button(state, X10_X, BUTTON_Y_POS, BUTTON_SIZE, BUTTON_SIZE, x10_callback);
    init_button(state, START_X, BUTTON_Y_POS, BUTTON_SIZE, BUTTON_SIZE, pause_callback);
    init_button(state, CLEAR_X, BUTTON_Y_POS, BUTTON_SIZE, BUTTON_SIZE, clear_callback);
}

/* Clear Screen - Witkalk het scherm */
void clear_screen(SDL_Renderer *renderer) {
    SDL_SetRenderDrawColorFloat(renderer, COLOR_WHITE, COLOR_WHITE, COLOR_WHITE, COLOR_ALPHA_OPAQUE);
    SDL_RenderClear(renderer);
}

/* Helper function - decodebyte */
static uint8_t decode_byte(uint8_t value, uint8_t n) {
    if (n > MAX_BIT_INDEX) {
        return 0;
    }
    return (value >> n) & 1;
}

/* Printcube - Tekent vierkantjes voor levende cellen */
void printcube(SDL_Renderer *renderer, wko_state *state) {
    /* Loop door warme buffer en teken zwarte vierkantjes waar cellen leven */
    for (uint32_t i = 0; i < BUFFER_SIZE; i++) {
        for (uint8_t j = 0; j < BITS_PER_BYTE; j++) {
            if (decode_byte(state->grid->warm_grid[i], j)) {
                uint32_t cell_index = i * BITS_PER_BYTE + j;
                if (cell_index < GRID_WIDTH * GRID_HEIGHT) {
                    /* Bereken positie met formule: x + y * (ScreenWidth / CubeSize) */
                    uint32_t x = (cell_index % GRID_WIDTH) * CUBE_SIZE;
                    uint32_t y = (cell_index / GRID_WIDTH) * CUBE_SIZE;
                    display_primitief(renderer, state, SPRITE_CUBE, (float)x, (float)y);
                }
            }
        }
    }
}

/* Display UI Button with Hover Effect */
static void display_button(SDL_Renderer *renderer, wko_state *state, int x, int normal_sprite, int pressed_sprite) {
    int sprite_id = (state->mouseX > x && state->mouseX < x + BUTTON_SIZE && 
                     state->mouseY > BUTTON_Y_POS && state->mouseY < BUTTON_Y_POS + BUTTON_SIZE) 
                     ? pressed_sprite : normal_sprite;
    display_primitief(renderer, state, sprite_id,(float) x, BUTTON_Y_POS);
}

/* Display Speed Select Indicator */
static void display_select(SDL_Renderer *renderer, wko_state *state) {
    int x_pos;
    switch ((int)state->pump_speed) {
        case SPEED_X1:
            x_pos = X1_X;
            break;
        case SPEED_X5:
            x_pos = X5_X;
            break;
        case SPEED_X10:
            x_pos = X10_X + SELECT_X10_OFFSET;
            break;
        default:
            return;
    }
    display_primitief(renderer, state, SPRITE_SELECT, (float)x_pos, SELECT_Y_POS);
}

/* Display Start/Pause Button */
static void display_start_button(SDL_Renderer *renderer, wko_state *state) {
    int is_hovering = (state->mouseX > START_X && state->mouseX < START_X + BUTTON_SIZE && 
                       state->mouseY > BUTTON_Y_POS && state->mouseY < BUTTON_Y_POS + BUTTON_SIZE);
    
    int sprite_id;
    if (!state->paused) {
        sprite_id = is_hovering ? SPRITE_PAUSE_PRESSED : SPRITE_PAUSE;
    } else {
        sprite_id = is_hovering ? SPRITE_START_PRESSED : SPRITE_START;
    }
    
    display_primitief(renderer, state, sprite_id, START_X, BUTTON_Y_POS);
}

/* Printscreen - Toon de huidige staat van het WKO systeem (Dashboard) */
void printscreen(SDL_Renderer *renderer, wko_state *state) {
    /* Draw UI frame */
    display_primitief(renderer, state, SPRITE_FRAME, 0, HEIGHT);
    
    /* Draw all buttons */
    display_button(renderer, state, RESTART_X, SPRITE_RESTART, SPRITE_RESTART_PRESSED);
    display_button(renderer, state, X1_X, SPRITE_X1, SPRITE_X1_PRESSED);
    display_button(renderer, state, X5_X, SPRITE_X5, SPRITE_X5_PRESSED);
    display_button(renderer, state, X10_X, SPRITE_X10, SPRITE_X10_PRESSED);
    display_button(renderer, state, CLEAR_X, SPRITE_CLEAR, SPRITE_CLEAR_PRESSED);
    
    /* Draw special buttons */
    display_start_button(renderer, state);
    display_select(renderer, state);
}