#include <stdio.h>
#include <stdlib.h>

#include <SDL2/SDL.h>
#include "solution2_HoldAndWait.h"
#include "occupation.h"

//variable d'activation de la solution
static int solution_active = 0;

//variable dispo
static int dispo[4] = {1, 1, 1, 1};

/*===================================================================================================================*/
/*                               Fonction d'initialisation des valeurs des cases                                     */
/*===================================================================================================================*/

static int anneau_case_index (int colonne, int ligne){
    if (colonne == 4 && ligne == 4) return 0;
    if (colonne == 5 && ligne == 4) return 1;
    if (colonne == 5 && ligne == 5) return 2;
    if (colonne == 4 && ligne == 5) return 3;
    return -1;
}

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
/*                                       Fonctions d'activation de la Solution                                       */
/*===================================================================================================================*/

void anneau_set_actif2(int actif)
{
    solution_active = actif;
}

int anneau_est_actif2(void)
{
    return solution_active;
}

/*===================================================================================================================*/
/*                                    Fonctions de Soustraction Matricielle                                          */
/*===================================================================================================================*/

void soustractionMatricielle(int M1[], int M2[]){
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
    int V1[4];
    int V2[4];

    for (int i = 0; i < 4; i++)
    {
        V1[i] = M1[i];
        V2[i] = M2[i];
        if (V1[i] < V2[i]) return 0;
    }
    return 1;
}

/*===================================================================================================================*/
/*                            Fonctions De vérification de la contenace de l'anneau                                  */
/*===================================================================================================================*/

int anneau_contient2(int colonne, int ligne)
{
    if (colonne >= Case_Min && colonne < Case_Max && ligne >= Case_Min && ligne < Case_Max){
        return 1;
    }
    else
    {
        return 0;
    }
}

/*===================================================================================================================*/
/*                         Fonctions D'Entrée dans l'anneau si la condition est vérifier                             */
/*===================================================================================================================*/

int anneau_entrer2(Vehicule *v, int colonne, int ligne)
{
    //initialisation du booleen qui vérifie si la voiture entre bien dans l'anneau
    int entre = !anneau_contient2((*v).colonne, (*v).ligne) && anneau_contient2(colonne, ligne);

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
    
    int idx = anneau_case_index(ancien_colonne, ancien_ligne);

    if(idx != -1 && (*v).need[idx] == 1)
    {
        dispo[idx] += 1;
        (*v).need[idx] =0;
        printf("Case %d liberee | dispo = [%d %d %d %d]\n", idx, dispo[0], dispo[1], dispo[2], dispo[3]);
    }
}

