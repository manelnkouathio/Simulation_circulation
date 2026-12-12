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

/*===================================================================================================================*/
/*                        FONCTION DE DETECTION D'UN INTERBLOCAGE DANS L'ANNEAU                                      */
/*===================================================================================================================*/
/*
    Principe : on construit un graphe "qui attend qui" entre les véhicules
    présents dans l'anneau, puis on cherche un cycle.

    - case suivante libre (ou sortie de grille) -> la voiture peut avancer
    - case suivante occupée par une voiture de l'anneau -> dépendance
    - case suivante occupée par une voiture hors anneau -> bloquage temporaire
      que l'on ignore (cette voiture extérieure peut se libérer)

    Un cycle dans ce graphe = les voitures de l'anneau ne peuvent plus bouger.
*/
int detection_interblocage_anneau(Vehicule tab[], int max_vehicules)
{
    int attend[max_vehicules];   /* -1 = n'attend personne, sinon indice du bloqueur */
    int etat[max_vehicules];     /* 0 = blanc, 1 = gris, 2 = noir */

    for (int i = 0; i < max_vehicules; i++)
    {
        attend[i] = -1;
        etat[i] = 0;
    }

    /* Construction du graphe d'attente entre les véhicules de l'anneau */
    for (int i = 0; i < max_vehicules; i++)
    {
        if (!tab[i].actif || !anneau_contient2(tab[i].colonne, tab[i].ligne))
            continue;

        Vehicule suivant = tab[i];
        deplacer_voiture(&suivant);

        /* La voiture sort de la grille : elle peut avancer */
        if (!suivant.actif)
            continue;

        /* La case suivante est libre : elle peut avancer */
        if (occupation_case_libre(suivant.colonne, suivant.ligne))
            continue;

        /* La case suivante est occupée : on cherche par qui */
        int j = occupation_vehicule(suivant.colonne, suivant.ligne);

        /* On ne garde que les blocages entre véhicules de l'anneau */
        if (j != -1 && j < max_vehicules && tab[j].actif &&
            anneau_contient2(tab[j].colonne, tab[j].ligne))
        {
            attend[i] = j;
        }
        /* Sinon (bloqueur hors anneau) : blocage temporaire, on ignore */
    }

    /* Recherche d'un cycle (chaque noeud a au plus une arête sortante) */
    for (int i = 0; i < max_vehicules; i++)
    {
        if (attend[i] == -1)
            continue;

        int c = i;
        while (c != -1 && etat[c] == 0)
        {
            etat[c] = 1;        /* gris : en cours d'exploration */
            c = attend[c];
        }

        if (c != -1 && etat[c] == 1)
            return 1;           /* on retombe sur un noeud gris => cycle */

        c = i;
        while (c != -1 && etat[c] == 1)
        {
            etat[c] = 2;        /* noir : exploré, sans cycle */
            c = attend[c];
        }
    }

    return 0;
}