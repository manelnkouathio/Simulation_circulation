#ifndef VOITURE_H
#define VOITURE_H

#include <SDL2/SDL.h>


typedef enum { HAUT, DROITE, BAS, GAUCHE } Direction;

typedef struct {
    int       actif;         /* 1 = présent dans la simulation */
    int       type;          /* 0 à 15 = voitures, 16 = police, 17 = ambulance */
    Direction direction;
    float     x, y;          /* position en pixels */
    float     vitesse;       /* pixels par image */
} Vehicule;

#endif