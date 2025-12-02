#ifndef ENGINE_H
#define ENGINE_H

#include <SDL3/SDL.h>
#include <stdint.h>
#include <time.h>
#include "config.h"

/* Forward declarations */
typedef struct wko_state wko_state;
typedef void (*ButtonClickCallback)(wko_state *state);
typedef struct button button;
typedef struct sprite sprite;

/* WKO Grid Buffers - Warmte en Koude buffers */
typedef struct {
    uint8_t cold_grid[BUFFER_SIZE];  /* Koude buffer - referentie */
    uint8_t warm_grid[BUFFER_SIZE];  /* Warme buffer - verwarmde data */
} wko_grid;

/* Button Structure */
struct button {
    int minX;
    int maxX;
    int minY;
    int maxY;
    button *next;
    ButtonClickCallback onClick;
};

/* Srite Structure - Voor het tekenen van sprites */
struct sprite {
    SDL_Texture *texture;
    float w;
    float h;
    struct sprite *next;
};

/* WKO System State - De complete staat van het WKO systeem */
struct wko_state {
    wko_grid *grid;           /* De grid met warm en koud water */
    int mouseX;
    int mouseY;
    sprite *sprite_start;
    button *button_start;
    double pump_speed;        /* Snelheid van de pomp */
    clock_t timestamp;        /* Laatste keer dat een frame getriggerd is */
    uint8_t paused;
};

/* Primitief Management Functions */
void add_primitief(wko_state *state, char *bmp);
void init_primitief(sprite *prim, char *bmp);
void display_primitief(SDL_Renderer *renderer, wko_state *state, int id, float x, float y);
void draw_primitief(SDL_Renderer *renderer, sprite *prim, float x, float y);
SDL_Surface *get_surface(char *filename);
void call_primitieven(wko_state *state);

/* Button Management Functions */
void init_button(wko_state *state, int x, int y, int width, int height, ButtonClickCallback onClick);
void handle_button_callbacks(wko_state *state, SDL_Event *event);

#endif /* ENGINE_H */