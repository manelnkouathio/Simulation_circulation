#ifndef SOLUTION3_BANQUIER_H
#define SOLUTION3_BANQUIER_H

#include "voiture.h"

//fonction d'activation de la solution du banquier
void banquier_set_actif(int actif);

//fonction de verification de l'activation de la solution du banquier
int banquier_est_actif(void);

//fonction d'autorisation du deplacement selon l'algorithme du banquier adapte
int banquier_autorise(Vehicule tab[], int i, const Vehicule *suivant);

#endif