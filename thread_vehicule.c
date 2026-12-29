/*
    thread_vehicule.c
    Ce code gere les primitives de synchronisation (mutex, variable de condition)
    ainsi que la creation, l'arret et la jointure des threads associes aux vehicules.
*/

#include <stddef.h>
#include "thread_vehicule.h"

//initialisation di mutex de protection des données partagée
pthread_mutex_t mutex_simulation;

//variable de conditions
pthread_cond_t cond_simulation;

//variable indiquant l'activation ou la désactivaion des mécanisme de syncronisation
static int sync_initialisee = 0;

/*===================================================================================================================*/
/*                              FONCTION D'INITIALISATION DE LA SYNCRONISATION                                       */
/*===================================================================================================================*/

int simulation_sync_init(void)
{
    //ne reinitialise pas si la synchronisation est deja prete
    if (sync_initialisee){
        return 1;
    }

    //initialisation du mutex de simulation
    if (pthread_mutex_init(&mutex_simulation, NULL) != 0)
    {
        return 0;
    }

    //initialisation de la variable de condition (libere le mutex en cas d'echec)
    if (pthread_cond_init(&cond_simulation, NULL) != 0)
    {
        pthread_mutex_destroy(&mutex_simulation);
        return 0;
    }

    sync_initialisee = 1;
    return 1;
}

/*===================================================================================================================*/
/*                              FONCTION DE DESTRUCTION DES MECANISMES DE SYNC                                       */
/*===================================================================================================================*/

void simulation_sync_detruire(void)
{
    if (!sync_initialisee)
    {
        return ;
    }
    
    //destruction de la variable de condition puis du mutex
    pthread_cond_destroy(&cond_simulation);
    pthread_mutex_destroy(&mutex_simulation);
    sync_initialisee = 0;
}

/*===================================================================================================================*/
/*                                          FONCTION DE VEROUILLAGE DU MUTEX                                         */
/*===================================================================================================================*/

void simulation_verrouiller(void)
{
    pthread_mutex_lock(&mutex_simulation);
}

/*===================================================================================================================*/
/*                                        FONCTION DE DEVEROUILLAGE DU MUTEX                                         */
/*===================================================================================================================*/

void simulation_deverrouiller(void)
{
    pthread_mutex_unlock(&mutex_simulation);
}

/*===================================================================================================================*/
/*                                            FONCTION DE REVEIL DES TRHEADS                                         */
/*===================================================================================================================*/

void simulation_reveiller(void)
{
    //reveille tous les threads actuellement en attende sur cond_simulation
    pthread_cond_broadcast(&cond_simulation);
}

/*===================================================================================================================*/
/*                                   FONCTION DE MISE EN ATTENDTE DES TRHEADS                                          */
/*===================================================================================================================*/

void simulation_attendre(void)
{
    pthread_cond_wait(&cond_simulation, &mutex_simulation);
}

/*===================================================================================================================*/
/*                                          FONCTION DE ROUTINE DU THREAD                                            */
/*===================================================================================================================*/

static void *routine_wrapper(void *argument)
{
    //Recuperation des informations du véhicules
    ThreadVehicule *tv = (ThreadVehicule *)argument;

    //Exécution de la fonction du véhicule
    if((*tv).fonction != NULL)
    {
        (*tv).fonction(tv, (*tv).contexte);
    }

    //Signalement de la fin du thread
    simulation_verrouiller();
    (*tv).terminee = 1;
    simulation_reveiller();
    simulation_deverrouiller();

    return NULL;
}

/*===================================================================================================================*/
/*                                  FONCTION DE LANCEMENT(Creation) DU THREAD                                        */
/*===================================================================================================================*/

int thread_vehicule_lancer(ThreadVehicule *tv, int indice, FonctionVehicule fonction, void *contexte)
{

    //verification de la possiblité de lancer le thread
    if (tv  == NULL || (*tv).lance)
    {
        return 0;
    }

    //initialisation des informations
    (*tv).indice = indice;
    (*tv).terminee = 0;
    (*tv).arret_demande = 0;
    (*tv).fonction = fonction;
    (*tv).contexte = contexte;
    (*tv).lance = 1;

    //Creation du thread
    if (pthread_create(&(*tv).thread, NULL, routine_wrapper, tv) != 0)
    {
        (*tv).lance = 0;
        return 0;
    }

    return 1;
}

/*===================================================================================================================*/
/*                                   FONCTION DE DEMANDE D'ARRET DU THREAD                                           */
/*===================================================================================================================*/

void thread_vehicule_demander_arret(ThreadVehicule *tv)
{
    //Verification de la validité du pointeur
    if (tv == NULL)
    {
        return ;
    }

    simulation_verrouiller();
    (*tv).arret_demande = 1;
    simulation_reveiller();
    simulation_deverrouiller();
}

/*===================================================================================================================*/
/*                                   FONCTION D'ATTENTE DE LA FIN D'UN THREAD                                        */
/*===================================================================================================================*/

void thread_vehicule_joindre(ThreadVehicule *tv)
{
    if (tv == NULL || !(*tv).lance)
    {
        return;
    }

    //Attendre la fin d'exécution d'un thread
    pthread_join((*tv).thread, NULL);

    simulation_verrouiller();
    (*tv).lance = 0;
    (*tv).terminee = 1; 
    simulation_deverrouiller();
}

/*===================================================================================================================*/
/*                                   FONCTION DE VERIFICATION DE LA FIN D'UN THREAD                                  */
/*===================================================================================================================*/


int thread_vehicule_est_termine(ThreadVehicule *tv)
{
    int resultat;
    
    if (tv == NULL)
    {
        return 1;
    }

    
    //lecture protegee de l'etat de terminaison du thread
    simulation_verrouiller();
    resultat = (*tv).terminee;
    simulation_deverrouiller();

    return resultat;
}

