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
/*==========ù=========================================================================================================*/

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

typedef struct {
    int ligne;
    int colonne;
    Direction direction;
} Pas;

typedef struct {
    int          actif;      /* 1 = présent dans la simulation */
    int          colonne;
    int          ligne;
    Uint32       delai;
    Uint32       dernier_deplacement;
    TypeVehicule type;       /* choisit le type du vehicule */
    Direction    direction;  /* choisit l'orientation de l'image et le sens du déplacement */
    float        x, y;       /* position en pixels (coin haut-gauche du sprite) */
    float        vitesse;    /* pixels par image */
    Etat         etat;       /* roule ou arrêté (feu, piéton, etc.) */
    int          jeton;
    int          need[4];
    Pas          histo[MAX_PAS];
    int          nb_pas;
    int          en_recul;
} Vehicule;


/*===================================================================================================================*/
/*                                         APPEL DES FONCTIONS CONSTRUITES                                           */
/*===================================================================================================================*/

//fonction de creation(initialisation) de la voiture
Vehicule voiture_creer(TypeVehicule type, Direction dir, int colonne, int ligne, Uint32 delai);

//fonction de déplacement de la voiture
void deplacer_voiture(Vehicule *v);

//fonction de liberation des textures de la voitures
void liberer_textures(void);

//fonction de chargement des textures de la voitures
int charger_textures(SDL_Renderer *renderer);

//fonction d'affichage de la voiture
void affiche_voiture(SDL_Renderer *renderer, Vehicule *v );

int deplacer_voiture_recul(Vehicule *v);

#endif