/*
    occupation.c
    Ce code permet la gestion de l'occupation des cases dans la simulation de circulation.
    Il permet de vérifier si une case est libre ou occupée, d'occuper une case, de libérer une case et de déplacer les véhicules.
*/

#include <stdio.h>
#include <stdlib.h>
#include <SDL2/SDL.h>
#include "occupation.h"
#include "solution1_semaphore.h"
#include "solution2_HoldAndWait.h"
#include "solution3_banquier.h"
#include "solution4_correction.h"

static int occupation[N][N];

/*===================================================================================================================*/
/*                                      FONCTION D'INITIALISATION DES CASES                                          */
/*===================================================================================================================*/

void occupation_init(void)
{
    for (int i = 0; i < N; i++)
    {
        for (int c = 0; c < N; c++)
        {
            occupation[i][c] = -1;
        }
    }    
}

/*===================================================================================================================*/
/*                                    FONCTION DE VERIFICATION D'UNE CASE LIBRE                                      */
/*===================================================================================================================*/

int occupation_case_libre(int colonne, int ligne)
{
    //test si la voiture sort de la grille ou si la case est occupée
    if(colonne < 0 || colonne >= N || ligne < 0 || ligne >= N)
    {
        return 1;
    }
    if(occupation[ligne][colonne] == -1)
    {
        return 1;
    }

    else
    {
        return 0;
    }
}

/*===================================================================================================================*/
/*                          FONCTION DE RECUPERATION DU VEHICULE D'UNE CASE                                         */
/*===================================================================================================================*/

int occupation_vehicule(int colonne, int ligne)
{
    if (colonne >= 0 && colonne < N && ligne >= 0 && ligne < N)
    {
        return occupation[ligne][colonne];
    }
    return -1;
}

/*===================================================================================================================*/
/*                          FONCTION DE VERIFICATION DES CASES CRITIQUES OCCUPEE                                     */
/*===================================================================================================================*/

void occupation_placer(int colonne, int ligne, int indice)
{
    if (colonne >= 0 && colonne < N && ligne>= 0 && ligne < N)
    {
        occupation[ligne][colonne] = indice;
    }
}

/*===================================================================================================================*/
/*                                   FONCTION DE LIBERATION DE LA CASES OCCUPE                                       */
/*===================================================================================================================*/

void occupation_liberer(int colonne, int ligne)
{
    if (colonne >= 0 && colonne < N && ligne>= 0 && ligne < N)
    {
        occupation[ligne][colonne] = -1;
    }
}

/*===================================================================================================================*/
/*                                     FONCTION DE DEPLACEMENT DES VEHICULES                                         */
/*===================================================================================================================*/

int tenter_deplacement(Vehicule tab[], int i)
{
    //initialisation du véhicules test
    Vehicule *v = &tab[i];

    

    //initialisation de la prochaine case de la voiture
    Vehicule suivant = *v;
    deplacer_voiture(&suivant);

    //Faire sauter un tick a un véhicule qui vient de reculer
    if(!correction_autorise(i, v, suivant.colonne, suivant.ligne)) {
        (*v).etat = ARRET;
        return 0;
    }
    
    //fonction de désactivation de la voiture si il sort de la grille
    if (!suivant.actif) {
        occupation_liberer((*v).colonne, (*v).ligne);
        anneau_sortir(v, suivant.colonne, suivant.ligne);
        (*v).actif = 0;
        return 1;
    }

     //vérificaiton de l'etat d'occupation de la prochaine case
    if(!occupation_case_libre(suivant.colonne, suivant.ligne)) {
        (*v).etat = ARRET;
        return 0;
    }

    //SEMAPHORE N-1 : la voiture a-t-elle le droit d'entrer dans l'anneau ?
    if(!anneau_entrer(v, suivant.colonne, suivant.ligne)) {
        (*v).etat = ARRET;
        return 0;
    }

    //Solution 2 HOLD AND WAIT
    if(!anneau_entrer2(v, suivant.colonne, suivant.ligne)) {
        (*v).etat = ARRET;
        return 0;
    }

    if (!banquier_autorise(tab, i, &suivant)) 
    {
        (*v).etat = ARRET;
        return 0;
    }

    int anc_col = (*v).colonne;
    int anc_lig = (*v).ligne;

    //libération de l'ancienne case et occupation de la nouvelle case
    occupation_liberer((*v).colonne, (*v).ligne);
    deplacer_voiture(v);
    occupation_placer((*v).colonne, (*v).ligne, i);
    anneau_sortir(v, (*v).colonne, (*v).ligne);
    anneau_liberer_case2(v, anc_col, anc_lig);
    (*v).etat = ROULE;
    return 1;
}


