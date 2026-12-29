/*
    solution3_banquier.c
    Implementation de la solution 3 (algorithme du banquier adapte) :
    n'autorise un deplacement dans le carrefour que s'il laisse le systeme dans un etat sur.
*/

#include "solution3_banquier.h"
#include "detection_interblocage.h"

//variable d'activation de la solution du banquier
static int solution_active = 0;

/*===================================================================================================================*/
/*                                      FONCTION D'ACTIVATION DE LA SOLUTION                                         */
/*===================================================================================================================*/

void banquier_set_actif(int actif)
{
    solution_active = actif;
}

/*===================================================================================================================*/
/*                                     FONCTION DE VERIFICATION DE LA SOLUTION                                       */
/*===================================================================================================================*/

int banquier_est_actif(void)
{
    return solution_active;
}

/*===================================================================================================================*/
/*                                    Fonction de Calcul du need des véhicules                                       */
/*===================================================================================================================*/

void calcul_need(const Vehicule *v, int need[4])
{
    //travaille sur une copie du vehicule pour simuler sa trajectoire restante
    Vehicule copie = *v;
    for (int q = 0; q < 4; q++) need[q] = 0;

    //marque chaque quadrant traverse jusqu'a la sortie du carrefour ou de la grille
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
    //ressources actuellement disponibles et tableau des vehicules pouvant terminer
    int work[4] = {1, 1, 1, 1};
    int fini[MAX_VEHICULES];

    //initialise fini et retire de work les quadrants deja occupes
    for (int k = 0; k < MAX_VEHICULES; k++) {
        int q = etat[k].actif ? quadrant_index(etat[k].colonne, etat[k].ligne) : -1;
        fini[k] = (q == -1);
        if (q != -1) work[q] = 0;
    }

    //cherche iterativement des vehicules capables de liberer leur quadrant
    int progres = 1;
    while (progres) {
        progres = 0;
        for (int k = 0; k < MAX_VEHICULES; k++) {
            if (fini[k]) continue;

            //calcul des quadrants encore necessaires au vehicule k
            int need[4];
            calcul_need(&etat[k], need);

            //verifie si tous les besoins du vehicule k sont couverts par work
            int possible = 1;
            for (int q = 0; q < 4; q++){
                if (need[q] > work[q]) possible = 0;
            }

            //si possible, on libere son quadrant et on marque le vehicule comme termine
            if (possible) {
                work[quadrant_index(etat[k].colonne, etat[k].ligne)] = 1;
                fini[k] = 1;
                progres = 1;
            }
        }
    }

    //l'etat est sur uniquement si tous les vehicules ont pu terminer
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
    //si la solution est inactive ou si la cible est hors du carrefour, on autorise
    if (!solution_active) return 1;
    if (quadrant_index((*suivant).colonne, (*suivant).ligne) == -1) return 1;

    //copie de l'etat global pour simuler le deplacement du vehicule i
    Vehicule etat[MAX_VEHICULES];
    for (int k = 0; k < MAX_VEHICULES; k++) 
        etat[k] = tab[k];
    
    etat[i] = *suivant;

    //autorise le deplacement uniquement si l'etat simule reste sur
    return est_sur(etat);
}