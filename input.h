#ifndef INPUT_H
#define INPUT_H

#include <SDL3/SDL.h>
#include <stdlib.h>

#include "engine.h"

/* Input Event Handling */
void input_handle_event(wko_state *state, SDL_Event *event);

#endif /* INPUT_H */