#ifndef SOLUTION4_CORRECTION_H
#define SOLUTION4_CORRECTION_H

#include "voiture.h"

//Demande une correction pour le prochain tick
void demander_correction(void);

//Execute la correction uniquement si une demande est en attente
int appliquer_correction_si_demandee(Vehicule tab[], int nb_vehicules);

//Annule une demande ou une correction en cours (utile pour REPLAY)
void reinitialiser_correction(void);

//fonction d'application de l'interblocage
int appliquer_correction(Vehicule tab[], int nb_vehicules);

//fonction d'autorisation de correction
int correction_autorise(int i, const Vehicule *v, int colonne, int ligne);

#endif