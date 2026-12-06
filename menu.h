#ifndef MENU_H
#define MENU_H

#include <SDL2/SDL_ttf.h>

int menu_init(void);
void menu_quitter(void);
int menu_clic(int x, int y);
void menu_afficher(SDL_Renderer *renderer, int vitesse);

#endif