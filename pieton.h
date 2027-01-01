#ifndef PIETON_H
#define PIETON_H

#include <SDL2/SDL.h>
#include "voiture.h"

//constantes de gestion des pietons et des passages
#define MAX_PIETONS 20
#define NB_PASSAGES 4

// Les quatre passages piétons du carrefour
typedef enum {
    PASSAGE_NORD = 0,
    PASSAGE_SUD,
    PASSAGE_OUEST,
    PASSAGE_EST
} Passage;

//fonctions d'activation, de desactivation et de reinitialisation
int pietons_est_actif(void);
void pietons_activer(void);
void pietons_desactiver(void);
void pietons_reinitialiser(void);

//fonction qui retourne le passage pieton correspondant a une case (-1 sinon)
int passage_de_case(int colonne, int ligne);

//fonctions de gestion du verrou lecteur-redacteur sur un passage
int rw_entrer_lecture(int passage);
void rw_sortir_lecture(int passage);
int rw_entrer_ecriture(int passage);
void rw_sortir_ecriture(int passage);

//fonction qui retourne le nombre de pietons actuellement sur un passage
int rw_nb_lecteurs(int passage);

//fonctions de mise a jour des feux (cycle 5 ticks) et d'animation des pietons
void pietons_maj_feux(int tick);
void pietons_ajouter_aleatoire(void);
void pietons_avancer(void);

//fonctions de chargement, liberation et affichage des pietons
int charger_texture_pieton(SDL_Renderer *renderer);
void liberer_texture_pieton(void);
void afficher_pietons(SDL_Renderer *renderer);

//fonction d'affichage des quatre feux de signalisation
void afficher_feux(SDL_Renderer *renderer);

//fonctions de reservation et de liberation d'un passage par un vehicule
int  pieton_autoriser_entree_vehicule(Vehicule *v, int colonne, int ligne);
void pieton_maj_reservation_vehicule(Vehicule *v);
void pieton_liberer_reservation_vehicule(Vehicule *v);

#endif