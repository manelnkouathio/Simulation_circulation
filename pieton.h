#ifndef PIETON_H
#define PIETON_H

#include <SDL2/SDL.h>
#include "voiture.h"

#define MAX_PIETONS 20
#define NB_PASSAGES 4

// Les quatre passages piétons du carrefour
typedef enum {
    PASSAGE_NORD = 0,
    PASSAGE_SUD,
    PASSAGE_OUEST,
    PASSAGE_EST
} Passage;

//fonction d'activation et de désactivations 

int pietons_est_actif(void);
void pietons_activer(void);
void pietons_desactiver(void);
void pietons_reinitialiser(void);

//fonction qui retourne le passa pieton correspondants 
int passage_de_case(int colonne, int ligne);

int rw_entrer_lecture(int passage);
void rw_sortir_lecture(int passage);
int rw_entrer_ecriture(int passage);
void rw_sortir_ecriture(int passage);

int rw_nb_lecteurs(int passage);


void pietons_maj_feux(int tick);
void pietons_ajouter_aleatoire(void);
void pietons_avancer(void);

int charger_texture_pieton(SDL_Renderer *renderer);
void liberer_texture_pieton(void);
void afficher_pietons(SDL_Renderer *renderer);

void afficher_feux(SDL_Renderer *renderer);

int  pieton_autoriser_entree_vehicule(Vehicule *v, int colonne, int ligne);
void pieton_maj_reservation_vehicule(Vehicule *v);
void pieton_liberer_reservation_vehicule(Vehicule *v);

#endif