#include "input.h"
#include "game.h"

/* Handle Mouse Button Events */
static void handle_mouse_button(wko_state *state, SDL_Event *event) {
    if (event->button.button == SDL_BUTTON_LEFT) {
        /* Check if button was clicked */
        handle_button_callbacks(state, event);
        
        /* Handle grid cell interaction */
        int mouseX = (int)event->button.x;
        int mouseY = (int)event->button.y;
        handle_cell_interaction(state, mouseX, mouseY, 1);
        
    } else if (event->button.button == SDL_BUTTON_RIGHT) {
        /* Handle grid cell erasing */
        int mouseX = (int)event->button.x;
        int mouseY = (int)event->button.y;
        handle_cell_interaction(state, mouseX, mouseY, 0);
    }
}

/* Handle Mouse Motion Events */
static void handle_mouse_motion(wko_state *state, SDL_Event *event) {
    int mouseX = (int)event->motion.x;
    int mouseY = (int)event->motion.y;

    /* Update mouse position for UI hover effects */
    state->mouseX = mouseX;
    state->mouseY = mouseY;

    /* Handle drawing while dragging */
    if (event->motion.state & SDL_BUTTON_LMASK) {
        handle_cell_interaction(state, mouseX, mouseY, 1);
    } else if (event->motion.state & SDL_BUTTON_RMASK) {
        handle_cell_interaction(state, mouseX, mouseY, 0);
    }
}

/* Main Input Event Handler */
void input_handle_event(wko_state *state, SDL_Event *event) {
    switch (event->type) {
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
            handle_mouse_button(state, event);
            break;
            
        case SDL_EVENT_MOUSE_MOTION:
            handle_mouse_motion(state, event);
            break;
            
        default:
            break;
    }
}