#ifndef SOLUTION2_HOLDANDWAIT_H
#define SOLUTION2_HOLDANDWAIT_H

#include "voiture.h"
#include "solution1_semaphore.h"

//Fonctions d'activation de la Solution 2
int anneau_est_actif2(void);
void anneau_set_actif2(int actif);

//Fonctions D'Entrée dans l'anneau si la condition est vérifier
int anneau_entrer2(Vehicule *v, int colonne, int ligne);

//Fonction d'initialisation de la variable dispo
void anneau_init2(void);

//Fonctions DE Liberation de la case
void anneau_liberer_case2(Vehicule *v, int ancienne_col, int ancienne_lig);

#endif 
