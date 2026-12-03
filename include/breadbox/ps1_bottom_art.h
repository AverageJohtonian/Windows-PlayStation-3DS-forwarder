#pragma once
#include <stdbool.h>

/* One 320x240 PNG per PS1 ROM, loaded once for the play session. */
bool ps1_bottom_art_load(const char *rom_path);
void ps1_bottom_art_draw(void);
void ps1_bottom_art_release(void);
