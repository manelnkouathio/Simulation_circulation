#ifndef INTERFACE_H
#define INTERFACE_H

#include <SDL2/SDL.h>
#include "voiture.h"

//Fonction de dessin du terrain
void dessiner_terrain(SDL_Renderer *renderer);

//fonction de dessin d'un circle
void fill_circle(SDL_Renderer *renderer, int cx, int cy, int radius);

//fonction de bascule entre l'affichage classique et le rond-point
void basculer_affichage_rond_point(void);

#endif