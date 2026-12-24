#include <stdio.h>
#include <stdlib.h>

#include <SDL2/SDL.h>
#include "solution4_correction.h"
#include "occupation.h"
#include "solution1_semaphore.h"
#include "solution2_HoldAndWait.h"


static int solution_active = 0;

/*===================================================================================================================*/
/*                                       FONCTION D'ACTIVATION DE LA SOLUTION                                        */
/*===================================================================================================================*/

void correction_set_actif(int actif)
{
    solution_active = actif;
}

/*===================================================================================================================*/
/*                                      FONCTION DE VERIFICATION DE LA SOLUTION                                      */
/*===================================================================================================================*/

int correction_est_actif(void)
{
    return solution_active;
}

/*===================================================================================================================*/
/*                                      FONCTION D'ACTION EN CAS D'INTERBLOCAGE                                      */
/*===================================================================================================================*/

static int est_dans_carrefour(int colonne, int ligne)
{
    return colonne >= 4 && colonne < 6 && ligne >=4 && ligne < 6; 
}

int appliquer_correction(Vehicule tab[], int nb_vehicules)
{
    if (!solution_active) return 0;

    //Sorti de la boucle si une solution est actfi
    if (anneau_est_actif2() || anneau_est_actif()) return 0;

    if (!detecter_interblocage(tab, nb_vehicules)) return 0;

    for (int i = 0; i < nb_vehicules; i++)
    {
        Vehicule *v = &tab[i];

        //On ignore les véhicules qui ne sont plus actifs
        if (!(*v).actif) continue;
        if (!est_dans_carrefour((*v).colonne, (*v).ligne)) continue;
        if ((*v).en_recul > 0) continue;
        if ((*v).nb_pas <= 0) continue;

        //Verifie que le véhicule est réellement bloqué
        Vehicule suivant = *v;
        deplacer_voiture(&suivant);

        if (!suivant.actif) continue;
        if (occupation_case_libre(suivant.colonne, suivant.ligne)) continue;

        //Recupère la case précédente depuis l'historique
        Pas precedent = (*v).histo[(*v).nb_pas - 1];

        if (precedent.colonne < 0 || precedent.colonne >=N || precedent.ligne < 0 || precedent.ligne >= N) continue;

        if (!occupation_case_libre(precedent.colonne, precedent.ligne)) continue;

        int ancienne_col = (*v).colonne;
        int ancienne_lig = (*v).ligne;

        if(!deplacer_voiture_recul(v)) continue;

        //Mise à jour atomique de la grille d'occupatin
        occupation_liberer(ancienne_col, ancienne_lig);
        occupation_placer((*v).colonne, (*v).ligne, i);

        (*v).etat = RECUL;
        (*v).en_recul = 1;

        // Un seul véhicule recule par détection
        return 1;
    }

    return 0;
}