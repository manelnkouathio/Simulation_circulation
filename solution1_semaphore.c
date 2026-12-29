/* Solution1_Semaphore.c 

    Implémentation de la solution 1 avec sémaphore pour la gestion de l'anneau d'interblocage.

*/
#include <semaphore.h>

#include "solution1_semaphore.h"

//initialisation des sémaphores et des variables d'activation
static sem_t sem_anneau;
static int sem_pret = 0;
static int solution_active = 0;

/*===================================================================================================================*/
/*                                       FONCTION D'ACTIVATION DE LA SOLUTION                                        */
/*===================================================================================================================*/

void anneau_set_actif(int actif)
{
    solution_active = actif;
}

/*===================================================================================================================*/
/*                                      FONCTION DE VERIFICATION DE LA SOLUTION                                      */
/*===================================================================================================================*/

int anneau_est_actif(void)
{
    return solution_active;
}

/*===================================================================================================================*/
/*                              FONCTION DE VERIFICATION D'ENTRE DANS LE ROND POINT                                  */
/*===================================================================================================================*/

int anneau_entrer(Vehicule *v, int colonne, int ligne)
{
    //initialisation du booleen qui vérifie si la voiture entre bien dans l'anneau
    int entre = !anneau_contient((*v).colonne, (*v).ligne) && anneau_contient(colonne, ligne);

    if(!solution_active || !entre) return 1;

    if (sem_trywait(&sem_anneau) != 0) return 0;

    (*v).jeton = 1;
    return 1;
}


/*===================================================================================================================*/
/*                                         FONCTION DE SORTIE DE L'ANNEAU                                            */
/*===================================================================================================================*/

void anneau_sortir(Vehicule *v, int colonne, int ligne)
{
    //Vérification de la sortir de l'anneau
    if ((*v).jeton && !anneau_contient(colonne, ligne))
    {
        sem_post(&sem_anneau);
        (*v).jeton = 0;
    }
}

/*===================================================================================================================*/
/*                                    FONCTION DE VERIFICATION D'APPARTENANCE                                        */
/*===================================================================================================================*/

int anneau_contient(int colonne, int ligne)
{
    return (colonne >= Case_Min && colonne < Case_Max && ligne >= Case_Min && ligne < Case_Max);
}

/*===================================================================================================================*/
/*                                       FONCTION DD'INITIALISATION DE L'ANNEAU                                      */
/*===================================================================================================================*/

void anneau_init(void)
{
    //detruit l'ancien semaphore s'il etait deja initialise
    if (sem_pret)
    {
        sem_destroy(&sem_anneau);
    }

    //initialisation du semaphore avec capacite_anneau jetons
    sem_init(&sem_anneau, 0, capacite_anneau);
    sem_pret = 1;
}

/*===================================================================================================================*/
/*                                   FONCTION DE DESTRUCTION DE L'ANNEAU D'ENTRE                                     */
/*===================================================================================================================*/

void anneau_detruire(void)
{
    //liberation du semaphore s'il est actif
    if (sem_pret)
    {
        sem_destroy(&sem_anneau);
        sem_pret = 0;
    }
}