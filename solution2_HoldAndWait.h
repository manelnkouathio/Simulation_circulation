#ifndef SOLUTION2_HOLDANDWAIT_H
#define SOLUTION2_HOLDANDWAIT_H

#define Case_Min 4
#define Case_Max 6

#include "voiture.h"

int anneau_est_actif2(void);
void anneau_set_actif2(int actif);
int anneau_entrer2(Vehicule *v, int colonne, int ligne);
int anneau_contient2(int colonne, int ligne);
void anneau_init2(void);
void anneau_liberer_case2(Vehicule *v, int ancienne_col, int ancienne_lig);

#endif 
