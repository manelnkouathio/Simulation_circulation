#ifndef THREAD_VEHICULE_H
#define THREAD_VEHICULE_H

#include <pthread.h>
#include "voiture.h"

//declaration anticipee de la structure de gestion d'un thread vehicule
typedef struct ThreadVehicule ThreadVehicule;

//type de pointeur de fonction executee par un thread vehicule
typedef void  *(*FonctionVehicule)(ThreadVehicule *tv, void *contexte);

//structure contenant l'etat et les parametres d'un thread vehicule
struct ThreadVehicule 
{
    pthread_t thread;
    int indice;
    int lance;
    int terminee;
    int arret_demande;
    FonctionVehicule fonction;
    void *contexte;
};

//mutex et variable de condition partages pour la synchronisation des threads
extern pthread_mutex_t mutex_simulation;
extern pthread_cond_t cond_simulation;

//fonction d'initialisation de la synchronisation
int simulation_sync_init(void);

//fonction de destruction de la synchronisation
void simulation_sync_detruire(void);

//fonction de verrouillage du mutex de simulation
void simulation_verrouiller(void);

//fonction de deverrouillage du mutex de simulation
void simulation_deverrouiller(void);

//fonction de reveil de tous les threads en attente
void simulation_reveiller(void);

//fonction de mise en attente du thread courant sur la variable de condition
void simulation_attendre(void);

//fonction de creation et de lancement d'un thread vehicule
int thread_vehicule_lancer(ThreadVehicule *tv, int indice, FonctionVehicule fonction, void *contexte);

//fonction de demande d'arret d'un thread vehicule
void thread_vehicule_demander_arret(ThreadVehicule *tv);

//fonction d'attente de la fin d'un thread vehicule
void thread_vehicule_joindre(ThreadVehicule *tv);

//fonction de verification de la fin d'un thread vehicule
int thread_vehicule_est_termine(ThreadVehicule *tv);

#endif