/*
    solution4_correction.c
    Implementation de la solution 4 (correction d'interblocage) :
    selectionne une victime dans le carrefour et fait reculer la chaine de vehicules
    bloquee derriere elle jusqu'a degager le carrefour.
*/

#include "solution4_correction.h"
#include "occupation.h"
#include "solution1_semaphore.h"

//variable indiquant qu'une demande de correction a ete faite
static int correction_demandee = 0;

//variable indiquant qu'une correction est en cours
static int correction_en_cours = 0;

//variable d'intialisation de la victime contenant l'indice de la victime
static int victime = -1;

/*===================================================================================================================*/
/*                                   FONCTION DE DEMANDE DE LA CORRECTION                                            */
/*===================================================================================================================*/

void demander_correction(void)
{
    if (!correction_en_cours)
    {
        correction_demandee = 1;
    }
}

/*===================================================================================================================*/
/*                                FONCTION DE REINITIALISATION DE LA CORRECTION                                      */
/*===================================================================================================================*/

void reinitialiser_correction(void)
{
    //remet a zero les drapeaux de correction et oublie la victime
    correction_demandee = 0;
    correction_en_cours = 0;
    victime = -1;
}

/*===================================================================================================================*/
/*                             FONCTION D'EXECUTION CONDITIONNELLE DE LA CORRECTION                                  */
/*===================================================================================================================*/

int appliquer_correction_si_demandee(Vehicule tab[], int nb_vehicules)
{
    //demarre une nouvelle correction si une demande est en attente
    if (!correction_en_cours)
    {
        if (!correction_demandee) return 0;
        correction_demandee = 0;
        correction_en_cours = 1;
        victime = -1;
    }

    int resultat = appliquer_correction(tab, nb_vehicules);

    //Fin de la correction si aucune victime n'a ete trouvee ou si elle est sortie
    if (victime < 0)
    {
        correction_en_cours = 0;
    }

    return resultat;
}

/*===================================================================================================================*/
/*                               FONCTION DE CONSTRUCTION DE LA CHAINE DE VEHICULE                                   */
/*===================================================================================================================*/

int construire_chaine(Vehicule tab[], int nb_vehicules, int victime, int chaine[], int *longueur)
{
    
    //tableau de véhicule déjà occupé
    int vus[MAX_VEHICULES] = {0};

    //variable contenant l'indice de la victime
    int courant = victime;

    //variable contenant le nombre de véhicule de la chaine
    int n = 0;

    while (1)
    {

        //Vérification si le céhicule et bien valide
        if (courant < 0 || courant >= nb_vehicules) return 0;
        if (vus[courant]) return 0;
        if (!tab[courant].actif) return 0;
        if (tab[courant].nb_pas <= 0) return 0;

        //Ajout du véhicule dans la chaine
        vus[courant] = 1;
        chaine[n++] = courant;

        //Recuperation de la dernière position occupé par le véhicule d'indice courant
        Pas precedent = tab[courant].histo[tab[courant].nb_pas - 1];
        
        //Vérification de la validité des coordonnées des cases
        if (precedent.colonne < 0 || precedent.colonne >= N || precedent.ligne < 0 || precedent.ligne >= N)
            return 0;
        
        //Verification de celui qui occupe la dernière case
        int occupant = occupation_vehicule(precedent.colonne, precedent.ligne);

        //Cas ou la case précedente est libre, 
        if (occupant == -1)
        {
            *longueur = n;
            return 1; 
        }

        //Cas ou la case précedente est occupé
        courant = occupant;
    }
}

/*===================================================================================================================*/
/*                                  FONCTION D'APPLICATION DU RECUL dE LA CHAINE                                     */
/*===================================================================================================================*/

void appliquer_recul_chaine(Vehicule tab[], const int chaine[], int longueur)
{
    //on parcour la chaine de véhicule par l'arrière  pour déplacer les derniers véhicules ainsi de suite
    for (int k = longueur - 1; k >= 0; k--)
    {
        //Recuperation du dernier véhicules
        int idx = chaine[k];
        Vehicule *v = &tab[idx];

        //Sauvegarde de l'ancienne position
        int ancienne_col = (*v).colonne;
        int ancienne_lig = (*v).ligne;

        //Effectuer le recul
        if (!deplacer_voiture_recul(v)) continue;

        //Acutalisation de la grille
        occupation_liberer(ancienne_col, ancienne_lig);
        occupation_placer((*v).colonne, (*v).ligne, idx);

        (*v).etat = RECUL;
    }
}

/*===================================================================================================================*/
/*                                  FONCTION D'AUTORISATION DE LA CORRECTION                                         */
/*===================================================================================================================*/

int correction_autorise(int i, const Vehicule *v, int colonne, int ligne)
{
    //si aucune correction n'est active, tout deplacement est autorise
    if (!correction_en_cours || victime < 0) return 1;

    //bloque l'avancement du vehicule victime pendant son recul
    if (i == victime) return 0;

    //refuser toute nouvelle entrée au centre
    return anneau_contient((*v).colonne, (*v).ligne) || !anneau_contient(colonne, ligne);
}

/*===================================================================================================================*/
/*                                  FONCTION D'APPLICATION DE LA CORRECTION                                          */
/*===================================================================================================================*/

int appliquer_correction(Vehicule tab[], int nb_vehicules)
{
    int chaine[MAX_VEHICULES];
    int longueur = 0;

    if (!correction_en_cours) return 0;

    //choisir une victime

    if (victime < 0) 
    {
        if (!detecter_interblocage(tab, nb_vehicules)) return 0;

        //Recherche d'un véhicule candidat
        for (int i = 0; i < nb_vehicules; i++) {

            if (tab[i].actif && anneau_contient(tab[i].colonne, tab[i].ligne) && construire_chaine(tab, nb_vehicules, i, chaine, &longueur)) 
            {
                victime = i;
                appliquer_recul_chaine(tab, chaine, longueur);
                return 1;
            }
        }
        return 0;
    }

    //continue à reculer jusqu'à sortir du centre
    if (anneau_contient(tab[victime].colonne, tab[victime].ligne)) 
    {
        if (!construire_chaine(tab, nb_vehicules, victime, chaine, &longueur)) 
        {
            //rendre impossible 
            victime = -1;   
            return 0;
        }
        appliquer_recul_chaine(tab, chaine, longueur);
        return 1;
    }

    // attendre que le centre soit vide
    for (int i = 0; i < nb_vehicules; i++)
    {
        if (tab[i].actif && anneau_contient(tab[i].colonne, tab[i].ligne)) return 0;
  
    }
    victime = -1;
    return 0;
}