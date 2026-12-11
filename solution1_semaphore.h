#ifndef SOLUTION1_SEMAPHORE_H
#define SOLUTION1_SEMAPHORE_H

#define Case_Min 4
#define Case_Max 6
#define capacite_anneau 3
#include "voiture.h"

//fonction qui verifier si la voiture est dans l'anneau
int anneau_contient(int colonne, int ligne);

//fonction d'initialisaion de l'anneau(sémaphore sem_anneau)
void anneau_init(void);

//fonction de destruction de l'anneau
void anneau_detruire(void);

//fonction de retour du nombre de jetons disponible
int anneau_jetons(void);

//fonction d'activation de la solution
void anneau_set_actif(int actif);

//fonction de verification de la solution
int anneau_est_actif(void);

//fonction de verification de l'entre dans le rond point
int anneau_entrer(Vehicule *v, int colonne, int ligne);

//fonction de la sortie de l'anneau
void anneau_sortir(Vehicule *v, int colonne, int ligne);

#endif 
