#ifndef SOLUTION3_BANQUIER_H
#define SOLUTION3_BANQUIER_H

#include "voiture.h"

void banquier_set_actif(int actif);
int banquier_est_actif(void);
int banquier_autorise(Vehicule tab[], int i, const Vehicule *suivant);

#endif