#ifndef VOITURE_H
#define VOITURE_H

#include <SDL2/SDL.h>

#define N 10
#define CELL_SIZE 80

void deplacer_voiture( int *ligne , Uint32 delai , Uint32 *dernier_deplacement);

void affiche_voiture(SDL_Renderer *renderer, SDL_Texture *texture_voiture, int colonne , int ligne );

#endif