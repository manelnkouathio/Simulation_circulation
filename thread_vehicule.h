#ifndef THREAD_VEHICULE_H
#define THREAD_VEHICULE_H

#include <pthread.h>
#include "voiture.h"

typedef struct ThreadVehicule ThreadVehicule;
typedef void  *(*FonctionVehicule)(ThreadVehicule *tv, void *contexte);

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

extern pthread_mutex_t mutex_simulation;
extern pthread_cond_t cond_simulation;

int simulation_sync_init(void);
void simulation_sync_detruire(void);

void simulation_verrouiller(void);
void simulation_deverrouiller(void);
void simulation_reveiller(void);
void simulation_attendre(void);

int thread_vehicule_lancer(ThreadVehicule *tv, int indice, FonctionVehicule fonction, void *contexte);

void thread_vehicule_demander_arret(ThreadVehicule *tv);
void thread_vehicule_joindre(ThreadVehicule *tv);
int thread_vehicule_est_termine(ThreadVehicule *tv);

#endif