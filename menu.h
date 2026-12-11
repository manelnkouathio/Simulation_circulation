#ifndef MENU_HEADER_H
#define MENU_HEADER_H


#include <SDL2/SDL_ttf.h>

#define INTERBLOCAGE_1 4
#define INTERBLOCAGE_2 5
#define INTERBLOCAGE_3 6
#define ACTIVER_SOLUTION_1 15
#define DESACTIVER_SOLUTION_1 16
#define ACTIVER_SOLUTION_2 17
#define DESACTIVER_SOLUTION_2 18


int menu_init(void);
void menu_quitter(void);
int menu_clic(int x, int y);
void menu_afficher(SDL_Renderer *renderer, int vitesse);

#endif