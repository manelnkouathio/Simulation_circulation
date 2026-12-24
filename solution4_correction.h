#ifndef SOLUTION4_CORRECTION_H
#define SOLUTION4_CORRECTION_H

#include "voiture.h"

void correction_set_actif(int actif);
int correction_est_actif(void);

//fonction d'application de l'interblocage
int appliquer_correction(Vehicule tab[], int nb_vehicules);

#endif