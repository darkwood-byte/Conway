#ifndef UI_H
#define UI_H

#include <SDL3/SDL.h>
#include "engine.h"

/* UI Initialization - Dashboard initialisatie */
void dashboard_init(wko_state *state);

/* UI Rendering - Dashboard functies */
void printscreen(SDL_Renderer *renderer, wko_state *state);  /* Toon huidige staat */
void printcube(SDL_Renderer *renderer, wko_state *state);    /* Teken vierkantjes */

/* Screen Management */
void clear_screen(SDL_Renderer *renderer);

#endif /* UI_H */