#include <stdio.h>
#include <stdlib.h>

#include <SDL2/SDL.h>

#include "occupation.h"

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
/*                     FONCTION D'OCCUPATION DES CASES LIBRES PAR LA VOITURE D'INDICE I                              */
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

    //fonction de désactivation de la voiture si il sort de la grille
    if (!suivant.actif) {
        occupation_liberer((*v).colonne, (*v).ligne);
        (*v).actif = 0;
        return 1;
    }

    //vérificaiton de l'etat d'occupation de la prochaine case
    if(!occupation_case_libre(suivant.colonne, suivant.ligne)) {
        (*v).etat = ARRET;
        return 0;
    }

    //libération de l'ancienne case et occupation de la nouvelle case
    occupation_liberer((*v).colonne, (*v).ligne);
    deplacer_voiture(v);
    occupation_placer((*v).colonne, (*v).ligne, i);
    (*v).etat = ROULE;
    return 1;
}