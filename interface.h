#ifndef INTERFACE_H
#define INTERFACE_H

#include<SDL2/SDL.h>
#include<math.h>


#define N 10
#define CELL_SIZE 80


//Fonction de dessin du terrain
void dessiner_terrain(SDL_Renderer *renderer);


//fonction de dessin d'un circle
void fill_circle(SDL_Renderer *renderer, int cx, int cy, int radius);

#endif