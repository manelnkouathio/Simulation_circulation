/*
    occupation.c
    Ce code permet la gestion de l'occupation des cases dans la simulation de circulation.
    Il permet de vérifier si une case est libre ou occupée, d'occuper une case, de libérer une case et de déplacer les véhicules.
*/

#include "occupation.h"
#include "solution1_semaphore.h"
#include "solution2_HoldAndWait.h"
#include "solution3_banquier.h"
#include "solution4_correction.h"
#include "pieton.h"

//grille memorisant l'indice du vehicule occupant chaque case (-1 si libre)
static int occupation[N][N];

/*===================================================================================================================*/
/*                                      FONCTION D'INITIALISATION DES CASES                                          */
/*===================================================================================================================*/

void occupation_init(void)
{
    //marque toutes les cases de la grille comme libres (-1)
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
    return occupation[ligne][colonne] == -1;
}

/*===================================================================================================================*/
/*                          FONCTION DE RECUPERATION DU VEHICULE D'UNE CASE                                         */
/*===================================================================================================================*/

int occupation_vehicule(int colonne, int ligne)
{
    //retourne l'indice du vehicule present si les coordonnees sont dans la grille
    if (colonne >= 0 && colonne < N && ligne >= 0 && ligne < N)
    {
        return occupation[ligne][colonne];
    }
    return -1;
}

/*===================================================================================================================*/
/*                                      FONCTION D'OCCUPATION D'UNE CASE                                             */
/*===================================================================================================================*/

void occupation_placer(int colonne, int ligne, int indice)
{
    //enregistre l'indice du vehicule sur la case si elle appartient a la grille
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
    //remet la case a l'etat libre (-1) si elle appartient a la grille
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
        pieton_liberer_reservation_vehicule(v);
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

    //solution 3 BANQUIER ADAPTER
    if (!banquier_autorise(tab, i, &suivant)) 
    {
        (*v).etat = ARRET;
        return 0;
    }

    //solution 5 PIETONS / FEUX : la voiture a-t-elle le droit de s'engager sur le passage ?
    if (!pieton_autoriser_entree_vehicule(v, suivant.colonne, suivant.ligne))
    {
        (*v).etat = ARRET;
        return 0;
    }

    //initialisation des anciennes et nouvelles colonnes
    int anc_col = (*v).colonne;
    int anc_lig = (*v).ligne;

    //libération de l'ancienne case et occupation de la nouvelle case
    occupation_liberer((*v).colonne, (*v).ligne);
    deplacer_voiture(v);
    occupation_placer((*v).colonne, (*v).ligne, i);
    pieton_maj_reservation_vehicule(v);
    anneau_sortir(v, (*v).colonne, (*v).ligne);
    anneau_liberer_case2(v, anc_col, anc_lig);
    (*v).etat = ROULE;
    return 1;
}


