#ifndef MENU_HEADER_H
#define MENU_HEADER_H

#include <SDL2/SDL_ttf.h>

//variable d'identificaiton des différents boutons
#define INTERBLOCAGE_1 4
#define INTERBLOCAGE_2 5
#define INTERBLOCAGE_3 6
#define ACTIVER_SOLUTION_1 15
#define DESACTIVER_SOLUTION_1 16
#define ACTIVER_SOLUTION_2 17
#define DESACTIVER_SOLUTION_2 18
#define ACTIVER_SOLUTION_3 19
#define DESACTIVER_SOLUTION_3 20
#define DECLENCHER_CORRECTION 21
#define TOGGLE_PIETONS 22
#define LANCEMENT_ALEATOIRE 10
#define PIETONS 22


//FOnction d'initialisation du menu
int menu_init(void);

//fonction de destruction du menu
void menu_quitter(void);

//Fonction de clique sur le bouton
int menu_clic(int x, int y);

//fonction d'affichage du menu
void menu_afficher(SDL_Renderer *renderer, int vitesse, int interblocage_detecte, int tick);

#endif