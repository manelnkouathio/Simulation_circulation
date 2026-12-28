#include "solution3_banquier.h"

static int solution_active = 0;

/*===================================================================================================================*/
/*                                 Fonction d'initialisation de la variable dispo                                    */
/*===================================================================================================================*/

void banquier_set_actif(int actif)
{
    solution_active = actif;
}

int banquier_est_actif(void)
{
    return solution_active;
}

/*===================================================================================================================*/
/*                               Fonction d'initialisation des valeurs des cases                                     */
/*===================================================================================================================*/

int quadrant_index(int colonne, int ligne)
{
    if (colonne == 4 && ligne == 4) return 0;
    if (colonne == 5 && ligne == 4) return 1;
    if (colonne == 5 && ligne == 5) return 2;
    if (colonne == 4 && ligne == 5) return 3;
    return -1;
}

/*===================================================================================================================*/
/*                                    Fonction de Calcul du need des véhicules                                       */
/*===================================================================================================================*/

void calcul_need(const Vehicule *v, int need[4])
{
    Vehicule copie = *v;
    for (int q = 0; q < 4; q++) need[q] = 0;

    while (1) {
        deplacer_voiture(&copie);
        if (!copie.actif) break;
        int q = quadrant_index(copie.colonne, copie.ligne);
        if (q == -1) break;
        need[q] = 1;
    }
}

/*===================================================================================================================*/
/*                                     Fonction de vérification d'un Etat SUR                                        */
/*===================================================================================================================*/

int est_sur(const Vehicule etat[])
{
    int work[4] = {1, 1, 1, 1};
    int fini[MAX_VEHICULES];

    for (int k = 0; k < MAX_VEHICULES; k++) {
        int q = etat[k].actif ? quadrant_index(etat[k].colonne, etat[k].ligne) : -1;
        fini[k] = (q == -1);
        if (q != -1) work[q] = 0;
    }

    int progres = 1;
    while (progres) {
        progres = 0;
        for (int k = 0; k < MAX_VEHICULES; k++) {
            if (fini[k]) continue;

            int need[4];
            calcul_need(&etat[k], need);

            int possible = 1;
            for (int q = 0; q < 4; q++){
                if (need[q] > work[q]) possible = 0;
            }

            if (possible) {
                work[quadrant_index(etat[k].colonne, etat[k].ligne)] = 1;
                fini[k] = 1;
                progres = 1;
            }
        }
    }

    for (int k = 0; k < MAX_VEHICULES; k++)
    {
        if (!fini[k]) return 0;
    }
    return 1;
}

/*===================================================================================================================*/
/*                                     Fonction d'autorisation du déplacement                                        */
/*===================================================================================================================*/

int banquier_autorise(Vehicule tab[], int i, const Vehicule *suivant)
{
    if (!solution_active) return 1;
    if (quadrant_index((*suivant).colonne, (*suivant).ligne) == -1) return 1;

    Vehicule etat[MAX_VEHICULES];
    for (int k = 0; k < MAX_VEHICULES; k++) 
        etat[k] = tab[k];
    
    etat[i] = *suivant;

    return est_sur(etat);
}