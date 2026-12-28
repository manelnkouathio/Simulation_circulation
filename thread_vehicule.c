#include <stddef.h>
#include "thread_vehicule.h"

pthread_mutex_t mutex_simulation;
pthread_cond_t cond_simulation;

static int sync_initialisee = 0;

int simulation_sync_init(void)
{
    if (sync_initialisee){
        return 1;
    }

    if (pthread_mutex_init(&mutex_simulation, NULL) != 0)
    {
        return 0;
    }

    if (pthread_cond_init(&cond_simulation, NULL) != 0)
    {
        pthread_mutex_destroy(&mutex_simulation);
        return 0;
    }

    sync_initialisee = 1;
    return 1;
}

void simulation_sync_detruire(void)
{
    if (!sync_initialisee)
    {
        return ;
    }
    
    pthread_cond_destroy(&cond_simulation);
    pthread_mutex_destroy(&mutex_simulation);
    sync_initialisee = 0;
}

void simulation_verrouiller(void)
{
    pthread_mutex_lock(&mutex_simulation);
}

void simulation_deverrouiller(void)
{
    pthread_mutex_unlock(&mutex_simulation);
}

void simulation_reveiller(void)
{
    pthread_cond_broadcast(&cond_simulation);
}

void simulation_attendre(void)
{
    pthread_cond_wait(&cond_simulation, &mutex_simulation);
}

static void *routine_wrapper(void *argument)
{
    ThreadVehicule *tv = (ThreadVehicule *)argument;

    if((*tv).fonction != NULL)
    {
        (*tv).fonction(tv, (*tv).contexte);
    }

    simulation_verrouiller();
    (*tv).terminee = 1;
    simulation_reveiller();
    simulation_deverrouiller();

    return NULL;
}

int thread_vehicule_lancer(ThreadVehicule *tv, int indice, FonctionVehicule fonction, void *contexte)
{
    if (tv  == NULL || (*tv).lance)
    {
        return 0;
    }

    (*tv).indice = indice;
    (*tv).terminee = 0;
    (*tv).arret_demande = 0;
    (*tv).fonction = fonction;
    (*tv).contexte = contexte;
    (*tv).lance = 1;

    if (pthread_create(&(*tv).thread, NULL, routine_wrapper, tv) != 0)
    {
        (*tv).lance = 0;
        return 0;
    }

    return 1;
}

void thread_vehicule_demander_arret(ThreadVehicule *tv)
{
    if (tv == NULL)
    {
        return ;
    }

    simulation_verrouiller();
    (*tv).arret_demande = 1;
    simulation_reveiller();
    simulation_deverrouiller();
}

void thread_vehicule_joindre(ThreadVehicule *tv)
{
    if (tv == NULL || !(*tv).lance)
    {
        return;
    }

    pthread_join((*tv).thread, NULL);

    simulation_verrouiller();
    (*tv).lance = 0;
    (*tv).terminee = 1; 
    simulation_deverrouiller();
}

int thread_vehicule_est_termine(ThreadVehicule *tv)
{
    int resultat;
    
    if (tv == NULL)
    {
        return 1;
    }

    simulation_verrouiller();
    resultat = (*tv).terminee;
    simulation_deverrouiller();

    return resultat;
}

