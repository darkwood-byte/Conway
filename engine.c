#include "engine.h"
#include <stdlib.h>
#include <stdio.h>

/* External renderer reference (defined in main.c) */
extern SDL_Renderer *renderer;

/* Surface Loading */
SDL_Surface *get_surface(char *filename) {
    SDL_Surface *surface = NULL;
    char *bmp_path = NULL;
    SDL_asprintf(&bmp_path, "%s%s", SDL_GetBasePath(), filename);
    surface = SDL_LoadBMP(bmp_path);
    if (!surface) {
        SDL_Log("Couldn't load bitmap: %s", SDL_GetError());
        SDL_free(bmp_path);
        return NULL;
    }
    SDL_free(bmp_path);
    return surface;
}

/* Primitief Initialization */
void init_primitief(sprite *prim, char *bmp) {
    SDL_Surface *temp = get_surface(bmp);
    if (!temp) {
        prim->texture = NULL;
        return;
    }
    prim->texture = SDL_CreateTextureFromSurface(renderer, temp);
    if (!prim->texture) {
        SDL_Log("Couldn't load bitmap: %s", SDL_GetError());
        prim->texture = NULL;
    } else {
        prim->h = (float)temp->h;
        prim->w = (float)temp->w;
    }
    SDL_DestroySurface(temp);
}

/* Add Primitief to Linked List */
void add_primitief(wko_state *state, char *bmp) {
    sprite *new_prim = malloc(sizeof(sprite));
    if (!new_prim) {
        SDL_Log("Memory allocation failed for sprite!");
        return;
    }

    init_primitief(new_prim, bmp);
    if (!new_prim->texture) {
        free(new_prim);
        return;
    }
    new_prim->next = NULL;

    if (!state->sprite_start) {
        state->sprite_start = new_prim;
    } else {
        sprite *current = state->sprite_start;
        int count = 0;
        while (current->next && count < SPRITE_TIMEOUT) {
            current = current->next;
            count++;
        }

        if (count >= SPRITE_TIMEOUT) {
            SDL_Log("Primitief list overflow!");
            SDL_DestroyTexture(new_prim->texture);
            free(new_prim);
            return;
        }
        current->next = new_prim;
    }
}

/* Draw Primitief - Teken een vierkantje */
void draw_primitief(SDL_Renderer *renderer, sprite *prim, float x, float y) {
    if (!prim || !prim->texture)
        return;
    SDL_FRect dst_rect;
    dst_rect.x = x;
    dst_rect.y = y;
    dst_rect.w = prim->w;
    dst_rect.h = prim->h;

    SDL_RenderTexture(renderer, prim->texture, NULL, &dst_rect);
}

/* Display Primitief by ID */
void display_primitief(SDL_Renderer *renderer, wko_state *state, int id, float x, float y) {
    if (!state->sprite_start)
        return;
    sprite *temp_pointer = state->sprite_start;
    for (int i = 0; i < id; i++) {
        if (!temp_pointer || !temp_pointer->next) {
            return;
        }
        temp_pointer = temp_pointer->next;
    }
    if (temp_pointer) {
        draw_primitief(renderer, temp_pointer, x, y);
    }
}

/* Initialize Button */
void init_button(wko_state *state, int x, int y, int width, int height, ButtonClickCallback onClick) {
    button *new_button = malloc(sizeof(button));
    if (!new_button) {
        SDL_Log("Memory allocation failed for button!");
        return;
    }
    
    new_button->minX = x;
    new_button->maxX = x + width;
    new_button->minY = y;
    new_button->maxY = y + height;
    new_button->onClick = onClick;
    new_button->next = NULL;
    
    if (!state->button_start) {
        state->button_start = new_button;
    } else {
        button *temp = state->button_start;
        int i = 0;
        while (temp->next) {
            temp = temp->next;
            i++;
            if (i > BUTTON_TIMEOUT) {
                SDL_Log("Button list overflow (possible infinite loop)");
                free(new_button);
                return;
            }
        }
        temp->next = new_button;
    }
}

/* Handle Button Click Events */
void handle_button_callbacks(wko_state *state, SDL_Event *event) {
    int mouseX = (int)event->button.x;
    int mouseY = (int)event->button.y;
    
    if (state->button_start != NULL) {
        button *temp_pointer = state->button_start;
        while (temp_pointer) {
            if (mouseX > temp_pointer->minX && mouseX < temp_pointer->maxX && 
                mouseY > temp_pointer->minY && mouseY < temp_pointer->maxY) {
                temp_pointer->onClick(state);
            }
            temp_pointer = temp_pointer->next;
        }
    }
}

/* Load All Primitieven */
void call_primitieven(wko_state *state) {
    add_primitief(state, "sprites/cube.bmp");
    add_primitief(state, "sprites/frame.bmp");
    add_primitief(state, "sprites/restart.bmp");
    add_primitief(state, "sprites/restart_presed.bmp");
    add_primitief(state, "sprites/1x.bmp");
    add_primitief(state, "sprites/1x_presed.bmp");
    add_primitief(state, "sprites/5x.bmp");
    add_primitief(state, "sprites/5x_presed.bmp");
    add_primitief(state, "sprites/10x.bmp");
    add_primitief(state, "sprites/10x_presed.bmp");
    add_primitief(state, "sprites/select.bmp");
    add_primitief(state, "sprites/start.bmp");
    add_primitief(state, "sprites/start_presed.bmp");
    add_primitief(state, "sprites/paused.bmp");
    add_primitief(state, "sprites/paused_presed.bmp");
    add_primitief(state, "sprites/C.bmp");
    add_primitief(state, "sprites/C_presed.bmp");
}