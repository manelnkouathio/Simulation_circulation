#ifndef VOITURE_H
#define VOITURE_H

#include <SDL2/SDL.h>

#define N 10
#define CELL_SIZE 80
#define NB_TYPES 16
#define MAX_PAS 32

#define MAX_VEHICULES 20


/*===================================================================================================================*/
/*                                       ENUMERATION DES DIFFERENTES VOITURES                                        */
/*===================================================================================================================*/

typedef enum {HAUT, DROITE, BAS, GAUCHE} Direction;

typedef enum {
    VOITURE_01, VOITURE_02, VOITURE_03, VOITURE_04,
    VOITURE_05, VOITURE_06, VOITURE_07, VOITURE_08,
    VOITURE_09, VOITURE_10, VOITURE_11, VOITURE_12,
    VOITURE_13, VOITURE_14, VOITURE_15, VOITURE_16
} TypeVehicule;

typedef enum {ROULE, ARRET, RECUL} Etat;


/*===================================================================================================================*/
/*                                 DEFINITION DE LA STRUCTURE D'UNE VOITURE                                          */
/*===================================================================================================================*/

//structure memorisant une position precedente dans l'historique du vehicule
typedef struct {
    int ligne;
    int colonne;
    Direction direction;
} Pas;

typedef struct {
    int          actif;      /* 1 = présent dans la simulation */
    int          colonne;    /* colonne actuelle dans la grille */
    int          ligne;      /* ligne actuelle dans la grille */
    TypeVehicule type;       /* choisit le type du vehicule */
    Direction    direction;  /* choisit l'orientation de l'image et le sens du déplacement */
    Etat         etat;       /* roule ou arrêté (feu, piéton, etc.) */
    int          passage_reserve;
    int          jeton;      /* 1 si le vehicule detient un jeton (solution 1) */
    int          need[4];    /* quadrants necessaires au vehicule (solution 2) */
    Pas          histo[MAX_PAS]; /* historique des positions pour le recul (solution 4) */
    int          nb_pas;     /* nombre de pas enregistres dans l'historique */
} Vehicule;


/*===================================================================================================================*/
/*                                         APPEL DES FONCTIONS CONSTRUITES                                           */
/*===================================================================================================================*/

//fonction de creation(initialisation) de la voiture
Vehicule voiture_creer(TypeVehicule type, Direction dir, int colonne, int ligne);

//fonction de déplacement de la voiture
void deplacer_voiture(Vehicule *v);

//fonction de liberation des textures de la voitures
void liberer_textures(void);

//fonction de chargement des textures de la voitures
int charger_textures(SDL_Renderer *renderer);

//fonction d'affichage de la voiture
void affiche_voiture(SDL_Renderer *renderer, Vehicule *v );

//fonction de recul de la voiture d'un pas dans son historique
int deplacer_voiture_recul(Vehicule *v);

#endif