#ifndef DETECTION_INTERBLOCAGE_H
#define DETECTION_INTERBLOCAGE_H

#include "voiture.h"

#define NB_QUADRANTS 4

//fonction de correspondance entre une case du carrefour et son indice de quadrant
int quadrant_index(int colonne, int ligne);

//  FONCTION D'INITIALISATION DES MATRICES
void etat_matrices_init(void);

//FONCTION D'ATTRIBUTIONDES VALEUR AU MATRICES
void etat_matrices_maj(const Vehicule tab[], int nb_vehicules);

// FONCTION DE DETECTION DE L'INTERBLOCAGE
int detecter_interblocage(const Vehicule tab[], int nb_vehicules);

#endif