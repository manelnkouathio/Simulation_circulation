#ifndef SOLUTION1_SEMAPHORE_H
#define SOLUTION1_SEMAPHORE_H

#define Case_Min 4
#define Case_Max 6
#define capacite_anneau 3
#include "voiture.h"

int anneau_contient(int colonne, int ligne);

void anneau_init(void);

void anneau_detruire(void);

int anneau_jetons(void);

void anneau_set_actif(int actif);

int anneau_est_actif(void);

int anneau_entrer(Vehicule *v, int colonne, int ligne);

void anneau_sortir(Vehicule *v, int colonne, int ligne);

#endif 
