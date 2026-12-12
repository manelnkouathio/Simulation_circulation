#ifndef SOLUTION2_HOLDANDWAIT_H
#define SOLUTION2_HOLDANDWAIT_H

#define Case_Min 4
#define Case_Max 6

#include "voiture.h"

//Fonctions d'activation de la Solution 2
int anneau_est_actif2(void);
void anneau_set_actif2(int actif);

//Fonctions D'Entrée dans l'anneau si la condition est vérifier
int anneau_entrer2(Vehicule *v, int colonne, int ligne);

//Fonctions De vérification de la contenace de l'anneau
int anneau_contient2(int colonne, int ligne);

//Fonction d'initialisation de la variable dispo
void anneau_init2(void);

//Fonctions DE Liberation de la case
void anneau_liberer_case2(Vehicule *v, int ancienne_col, int ancienne_lig);

//Fonction de détection de si les cases sont finies
int detection_dispo(void);

//Fonction de détection d'un interblocage circulaire entre les véhicules de l'anneau
int detection_interblocage_anneau(Vehicule tab[], int max_vehicules);

#endif 
