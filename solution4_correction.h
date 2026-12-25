#ifndef SOLUTION4_CORRECTION_H
#define SOLUTION4_CORRECTION_H

#include "voiture.h"

//fonction permettant l'activation et la désactivation de la solution
void correction_set_actif(int actif);
int correction_est_actif(void);

//fonction d'application de l'interblocage
int appliquer_correction(Vehicule tab[], int nb_vehicules);

//fonction d'autorisation de correction
int correction_autorise(int i, const Vehicule *v, int colonne, int ligne);

#endif