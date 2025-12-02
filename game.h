#ifndef GAME_H
#define GAME_H

#include "engine.h"

/* WKO System Management */
wko_state *wko_init_state(void);
void wko_cleanup(wko_state *state);

/* WKO Operations - Pomp en verwarmingsfuncties */
void pump(wko_state *state);           /* Pomp functie - verplaatst data */
void checktime(wko_state *state);      /* Controleert of genoeg tijd verstreken is */
void conway(wko_state *state);         /* Verwarmende spoel - past data aan */

/* System Control */
void wko_restart(wko_state *state);    /* Vul met random data */
void wko_clear(wko_state *state);      /* Leeg het systeem */

/* Pump Speed Control - Snelheid van de pomp */
void set_pump_speed_x1(wko_state *state);
void set_pump_speed_x5(wko_state *state);
void set_pump_speed_x10(wko_state *state);
void toggle_pump(wko_state *state);    /* Start/stop de pomp */

/* Grid Interaction */
void handle_cell_interaction(wko_state *state, int mouseX, int mouseY, uint8_t cell_state);

#endif /* GAME_H */