#include "game.h"
#include <stdlib.h>
#include <time.h>

/* Helper function - decodebyte: haalt bit uit byte */
static uint8_t decode_byte(uint8_t value, uint8_t n) {
    if (n > MAX_BIT_INDEX) {
        return 0;
    }
    return (value >> n) & 1;
}

/* Pump functie - verplaatst data van warm naar koud */
static void pump_data(wko_grid *grid) {
    for (size_t i = 0; i < BUFFER_SIZE; i++) {
        grid->cold_grid[i] = grid->warm_grid[i];
    }
}

/* Initialize WKO State */
wko_state *wko_init_state(void) {
    wko_state *state = malloc(sizeof(wko_state));
    if (!state) {
        SDL_Log("Memory allocation failed for WKO state!");
        return NULL;
    }
    
    state->grid = malloc(sizeof(wko_grid));
    if (!state->grid) {
        SDL_Log("Memory allocation failed for WKO grid!");
        free(state);
        return NULL;
    }
    
    state->timestamp = clock();
    state->pump_speed = SPEED_X1;
    state->paused = 0;
    state->mouseX = 0;
    state->mouseY = 0;
    state->sprite_start = NULL;
    state->button_start = NULL;
    
    return state;
}

/* Cleanup WKO State */
void wko_cleanup(wko_state *state) {
    if (!state)
        return;
        
    if (state->grid) {
        free(state->grid);
    }
    free(state);
}

/* Restart - Vul systeem met random data */
void wko_restart(wko_state *state) {
    srand((unsigned int)time(NULL));
    for (size_t i = 0; i < BUFFER_SIZE; i++) {
        state->grid->cold_grid[i] = (uint8_t)rand() & 0xFF;
        state->grid->warm_grid[i] = state->grid->cold_grid[i];
    }
}

/* Clear - Maak het systeem leeg */
void wko_clear(wko_state *state) {
    for (size_t i = 0; i < BUFFER_SIZE; i++) {
        state->grid->cold_grid[i] = 0x00;
        state->grid->warm_grid[i] = state->grid->cold_grid[i];
    }
}

/* Set Pump Speed */
void set_pump_speed_x1(wko_state *state) {
    state->pump_speed = SPEED_X1;
}

void set_pump_speed_x5(wko_state *state) {
    state->pump_speed = SPEED_X5;
}

void set_pump_speed_x10(wko_state *state) {
    state->pump_speed = SPEED_X10;
}

/* Toggle Pump - Start/Stop */
void toggle_pump(wko_state *state) {
    state->paused = !state->paused;
}

/* Handle Cell Interaction */
void handle_cell_interaction(wko_state *state, int mouseX, int mouseY, uint8_t cell_state) {
    if (mouseY < HEIGHT && mouseX < WIDTH && mouseX >= 0 && mouseY >= 0) {
        int gridX = mouseX / CUBE_SIZE;
        int gridY = mouseY / CUBE_SIZE;

        if (gridX >= 0 && gridX < GRID_WIDTH && gridY >= 0 && gridY < GRID_HEIGHT) {
            uint32_t cell_index = (uint32_t)(gridY * GRID_WIDTH + gridX);
            uint32_t byte_index = cell_index / BITS_PER_BYTE;
            uint8_t bit_index = (uint8_t)(cell_index % BITS_PER_BYTE);

            /* Codebyte - zet bit in byte */
            if (cell_state) {
                state->grid->cold_grid[byte_index] |= (uint8_t)(1 << bit_index);
                state->grid->warm_grid[byte_index] |= (uint8_t)(1 << bit_index);
            } else {
                state->grid->cold_grid[byte_index] &= (uint8_t)~(1 << bit_index);
                state->grid->warm_grid[byte_index] &= (uint8_t)~(1 << bit_index);
            }
        }
    }
}

/* Pump - Hoofdfunctie die data verplaatst */
void pump(wko_state *state) {
    pump_data(state->grid);
}

/* Conway - De verwarmende spoel die data aanpast volgens Conway's algoritme */
void conway(wko_state *state) {
    wko_grid *grid = state->grid;
    pump_data(grid);  /* Pomp eerst data naar cold voor referentie */

    /* Verwarmen - pas elke cel aan volgens Conway's regels */
    for (uint32_t i = 0; i < BUFFER_SIZE; i++) {
        for (uint8_t j = 0; j < BITS_PER_BYTE; j++) {
            uint32_t cell_index = i * BITS_PER_BYTE + j;
            if (cell_index >= GRID_WIDTH * GRID_HEIGHT)
                continue;

            uint32_t x = cell_index % GRID_WIDTH;
            uint32_t y = cell_index / GRID_WIDTH;

            /* Tel buren - kijk naar 8 meest nabije cellen */
            int live_neighbors = 0;

            for (int dy = -1; dy <= 1; dy++) {
                for (int dx = -1; dx <= 1; dx++) {
                    if (dx == 0 && dy == 0)
                        continue;  /* Skip de cel zelf */

                    int nx = (int)x + dx;
                    int ny = (int)y + dy;

                    if (nx >= 0 && nx < GRID_WIDTH && ny >= 0 && ny < GRID_HEIGHT) {
                        uint32_t neighbor_index = (uint32_t)(ny * GRID_WIDTH + nx);
                        uint32_t byte_index = neighbor_index / BITS_PER_BYTE;
                        uint8_t bit_index = (uint8_t)(neighbor_index % BITS_PER_BYTE);

                        if (decode_byte(grid->cold_grid[byte_index], bit_index)) {
                            live_neighbors++;
                        }
                    }
                }
            }

            /* Conway's 4 regels toepassen */
            uint8_t current_state = decode_byte(grid->cold_grid[i], j);
            uint8_t new_state = current_state;

            if (current_state) {
                /* Levende cel */
                if (live_neighbors < CONWAY_UNDERPOPULATION || live_neighbors > CONWAY_OVERPOPULATION) {
                    new_state = 0;  /* Regel 1 en 4: sterft */
                }
                /* Anders blijft leven (Regel 2) */
            } else {
                /* Dode cel */
                if (live_neighbors == CONWAY_REPRODUCTION) {
                    new_state = 1;  /* Regel 3: komt tot leven */
                }
            }

            /* Codebyte - schrijf nieuwe waarde naar warm_grid */
            if (new_state) {
                grid->warm_grid[i] |= (uint8_t)(1 << j);
            } else {
                grid->warm_grid[i] &= (uint8_t)~(1 << j);
            }
        }
    }
}

/* Checktime - Controleert of er genoeg tijd verstreken is */
void checktime(wko_state *state) {
    if (state->paused)
        return;
        
    double elapsed = (double)(clock() - state->timestamp) / CLOCKS_PER_SEC;
    double interval = (1.0 / state->pump_speed) / SPEED_DIVISOR;
    
    if (elapsed >= interval) {
        state->timestamp = clock();
        conway(state);  /* Voer verwarmingscyclus uit */
    }
}