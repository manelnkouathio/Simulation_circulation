#ifndef OCCUPATION_H
#define OCCUPATION_H

#include "voiture.h"
#include "detection_interblocage.h"

//FONCTION D'INITIALISATION DES CASES
void occupation_init(void);

//FONCTION DE VERIFICATION D'UNE CASE LIBRE
int occupation_case_libre(int colonne, int ligne);

//FONCTION DE RECUPERATION DU VEHICULE OCCUPANT UNE CASE (indice ou -1)
int occupation_vehicule(int colonne, int ligne);

//FONCTION D'OCCUPATION DES CASES
void occupation_placer(int colonne, int ligne, int indice);

//FONCTION DE LIBERATION DES CASES OCCUPEES
void occupation_liberer(int colonne, int ligne);

//FONCTION DE TENTATIVE DE DEPLACEMENT D'UNE VOITURE
int tenter_deplacement(Vehicule tab[], int i);

#endif