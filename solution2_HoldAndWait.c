/*
    solution2_HoldAndWait.c
    Implementation de la solution 2 (Hold and Wait) : un vehicule n'entre dans l'anneau
    que si tous les quadrants dont il a besoin sont disponibles simultanement.
*/

#include <stdio.h>
#include "solution2_HoldAndWait.h"
#include "detection_interblocage.h"

//variable d'activation de la solution
static int solution_active = 0;

//variable dispo
static int dispo[4] = {1, 1, 1, 1};

/*===================================================================================================================*/
/*                                 Fonction d'initialisation de la variable dispo                                    */
/*===================================================================================================================*/

void anneau_init2(void)
{
    for (int i = 0; i < 4; i++)
    {
        dispo[i] = 1;
    }
}

/*===================================================================================================================*/
/*                                       FONCTION D'ACTIVATION DE LA SOLUTION                                        */
/*===================================================================================================================*/

void anneau_set_actif2(int actif)
{
    solution_active = actif;
}

/*===================================================================================================================*/
/*                                      FONCTION DE VERIFICATION DE LA SOLUTION                                      */
/*===================================================================================================================*/

int anneau_est_actif2(void)
{
    return solution_active;
}

/*===================================================================================================================*/
/*                                    Fonctions de Soustraction Matricielle                                          */
/*===================================================================================================================*/

void soustractionMatricielle(int M1[], int M2[]){
    //reserve les quadrants demandes en soustrayant M2 de M1
    for (int i = 0; i < 4; i++)
    {
        M1[i] = M1[i] - M2[i]; 
    }
}

/*===================================================================================================================*/
/*                           Fonctions de vérification de la soustraction Matricielle                                */
/*===================================================================================================================*/

int possibleSoustractionMatricielle(int M1[], int M2[])
{
    //verifie pour chaque quadrant que la disponibilite M1 couvre le besoin M2
    for (int i = 0; i < 4; i++)
    {
        if (M1[i] < M2[i]) return 0;
    }
    return 1;
}

/*===================================================================================================================*/
/*                         Fonctions D'Entrée dans l'anneau si la condition est vérifier                             */
/*===================================================================================================================*/

int anneau_entrer2(Vehicule *v, int colonne, int ligne)
{
    //initialisation du booleen qui vérifie si la voiture entre bien dans l'anneau
    int entre = !anneau_contient((*v).colonne, (*v).ligne) && anneau_contient(colonne, ligne);

    if(!solution_active || !entre) return 1;

    //verificaiton de la possibilité d'entré dans l rond point
    if (possibleSoustractionMatricielle(dispo, (*v).need))
    {
        soustractionMatricielle(dispo, (*v).need);
        printf("Entree OK | dispo = [%d %d %d %d]\n", dispo[0], dispo[1], dispo[2], dispo[3]);
        return 1;
    }

    return 0;
}

/*===================================================================================================================*/
/*                                       Fonctions DE Liberation de la case                                          */
/*===================================================================================================================*/

void anneau_liberer_case2(Vehicule *v, int ancien_colonne, int ancien_ligne)
{
    if(!solution_active) return;
    
    //recupere l'indice du quadrant quitte par le vehicule
    int idx = quadrant_index(ancien_colonne, ancien_ligne);

    //libere le quadrant s'il etait encore reserve par ce vehicule
    if(idx != -1 && (*v).need[idx] == 1)
    {
        dispo[idx] += 1;
        (*v).need[idx] =0;
        printf("Case %d liberee | dispo = [%d %d %d %d]\n", idx, dispo[0], dispo[1], dispo[2], dispo[3]);
    }
}

