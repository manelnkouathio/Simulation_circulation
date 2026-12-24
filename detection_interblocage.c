#include <stdio.h>
#include "detection_interblocage.h"

//Matrice d'allocation
static int allocation[NB_QUADRANTS][NB_QUADRANTS];

//Matrice de requete
static int requete[NB_QUADRANTS][NB_QUADRANTS];

//matrice dispo
static int dispo[NB_QUADRANTS];



/*===================================================================================================================*/
/*                               Fonction d'initialisation des valeurs des cases                                     */
/*===================================================================================================================*/

static int quadrant_index(int colonne, int ligne)
{
    if (colonne == 4 && ligne == 4) return 0;
    if (colonne == 5 && ligne == 4) return 1;
    if (colonne == 5 && ligne == 5) return 2;
    if (colonne == 4 && ligne == 5) return 3;
    return -1;
    
}

/*===================================================================================================================*/
/*                                       FONCTION D'INITIALISATION DES MATRICES                                      */
/*===================================================================================================================*/

void etat_matrices_init(void)
{
    for (int i =0; i < NB_QUADRANTS; i++)
    {
        dispo[i] = 1;
        for (int j = 0; j <NB_QUADRANTS; j++)
        {
            allocation[i][j] = 0;
            requete[i][j] = 0;
        }
    }
}

/*===================================================================================================================*/
/*                                  FONCTION D'ATTRIBUTIONDES VALEUR AU MATRICES                                     */
/*===================================================================================================================*/

void etat_matrices_maj(const Vehicule tab[], int nb_vehicules)
{
    //initalisation de la matrice
    etat_matrices_init();

    for (int v = 0; v < nb_vehicules; v++)
    {
        if (!tab[v].actif) continue;

        //valeur des différents quadrants
        int i = quadrant_index(tab[v].colonne, tab[v].ligne);
        if (i == -1) continue;

        //Remplissage de la matrice d'allocation et de dispo
        allocation[i][i] = 1;
        dispo[i] = 0;

        //partie de remplissage de la matrice des requetes
        Vehicule suivant = tab[v];
        deplacer_voiture(&suivant);
        int j = quadrant_index(suivant.colonne, suivant.ligne);
        if(j != -1)
        {
            requete[i][j] = 1;
        }
    }
}

/*===================================================================================================================*/
/*                                      FONCTION DE DETECTION DE L'INTERBLOCAGE                                      */
/*===================================================================================================================*/

int detecter_interblocage(const Vehicule tab[], int nb_vehicules)
{
    etat_matrices_maj(tab, nb_vehicules);

    int nb_occupes = 0;

    for (int i = 0; i < NB_QUADRANTS; i++)
    {
        if (allocation[i][i] == 0) continue;

        nb_occupes++;

        int bloque = 0;
        for (int j = 0; j < NB_QUADRANTS; j++)
        {
            if (requete[i][j] == 1 && dispo[j] == 0)
            {
                bloque = 1;
                break;
            }
        }

        // Si au moins un véhicule dans le carrefour peut avancer, il n'y a pas interblocage total
        if (!bloque)
        {
            return 0;
        }
    }

    // Il y a interblocage seulement s'il y a des véhicules et qu'ils sont tous bloqués
    return (nb_occupes > 0);
}

/*===================================================================================================================*/
/*                               FONCTION D'AFFICHAGE DES MATRICES DANS LE TERMINALE                                 */
/*===================================================================================================================*/

void etat_matrices_afficher(void)
{
    printf("Dispo = [%d %d %d %d]\n", dispo[0], dispo[1], dispo[2], dispo[3]);
    printf("  A (Allocation)        Q (Requete)\n");
    for (int i = 0; i < NB_QUADRANTS; i++) {
        printf("[%d %d %d %d]           [%d %d %d %d]\n",
               allocation[i][0], allocation[i][1], allocation[i][2], allocation[i][3],
               requete[i][0],    requete[i][1],    requete[i][2],    requete[i][3]);
    }
}