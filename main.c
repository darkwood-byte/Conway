#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include "config.h"
#include "engine.h"
#include "game.h"
#include "ui.h"
#include "input.h"

/* Global SDL Objects */
SDL_Window *window = NULL;
SDL_Renderer *renderer = NULL;

/* SDL Application Initialization */
SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[]) {
    (void)argc;
    (void)argv;
    
    SDL_SetAppMetadata("Conway's WKO Systeem", "1.0", "WKO");
    
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    
    if (!SDL_CreateWindowAndRenderer("Conway's WKO Systeem", WIDTH, HEIGHT + UI_HEIGHT, 0, &window, &renderer)) {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    
    /* Initialize WKO system state */
    wko_state *state = wko_init_state();
    if (!state) {
        return SDL_APP_FAILURE;
    }
    
    /* Initialize dashboard (UI met sprites and buttons) */
    dashboard_init(state);
    
    /* Initialize WKO system with random state */
    wko_restart(state);
    
    *appstate = state;
    return SDL_APP_CONTINUE;
}

/* SDL Event Handler */
SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
    wko_state *state = (wko_state *)appstate;
    
    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;
    }
    
    /* Handle all input events */
    input_handle_event(state, event);
    
    return SDL_APP_CONTINUE;
}

/* Main WKO Loop - Update en Render Frame */
SDL_AppResult SDL_AppIterate(void *appstate) {
    wko_state *state = (wko_state *)appstate;
    
    /* Witkalk het scherm (dode cellen hoeven niet getekend te worden) */
    clear_screen(renderer);
    
    /* Checktime - controleert of er genoeg tijd verstreken is en voert daarna conway uit */
    checktime(state);
    
    /* Printcube - teken de gele vierkantjes voor levende cellen */
    printcube(renderer, state);
    
    /* Printscreen - toon dashboard met huidige staat */
    printscreen(renderer, state);
    
    /* Present frame */
    SDL_RenderPresent(renderer);
    
    return SDL_APP_CONTINUE;
}

/* Cleanup */
void SDL_AppQuit(void *appstate, SDL_AppResult result) {
    (void)result;
    wko_state *state = (wko_state *)appstate;
    
    if (state) {
        /* Cleanup primitieven */
        sprite *current_sprite = state->sprite_start;
        while (current_sprite) {
            sprite *next_prim = current_sprite->next;
            if (current_sprite->texture) {
                SDL_DestroyTexture(current_sprite->texture);
            }
            free(current_sprite);
            current_sprite = next_prim;
        }
        
        /* Cleanup buttons */
        button *current_button = state->button_start;
        while (current_button) {
            button *next_button = current_button->next;
            free(current_button);
            current_button = next_button;
        }
        
        /* Cleanup WKO system */
        wko_cleanup(state);
    }
    
    /* Cleanup SDL */
    if (renderer) {
        SDL_DestroyRenderer(renderer);
        renderer = NULL;
    }
    
    if (window) {
        SDL_DestroyWindow(window);
        window = NULL;
    }
    
    SDL_Quit();
    SDL_Log("WKO systeem afgesloten");
}