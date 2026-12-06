#ifndef MENU_H
#define MENU_H

#include <SDL2/SDL_ttf.h>

int menu_init(void);
void menu_quitter(void);
void menu_afficher(SDL_Renderer *renderer);

#endif