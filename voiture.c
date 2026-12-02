#include<stdio.h>
#include<stdlib.h>

#include<SDL2/SDL.h>
#include<math.h>
#include "voiture.h"


/*===================================================================================================================*/
/*                                       ENUMERATION DES DIFFERENTES VOITURES                                        */
/*===================================================================================================================*/


//Définition des variables des voitures
typedef enum {HAUT, DROITE, BAS, GAUCHE} Direction;

typedef enum {
    VOITURE_01, VOITURE_02, VOITURE_03, VOITURE_04,
    VOITURE_05, VOITURE_06, VOITURE_07, VOITURE_08,
    VOITURE_09, VOITURE_10, VOITURE_11, VOITURE_12,
    VOITURE_13, VOITURE_14, VOITURE_15, VOITURE_16
} TypeVehicule;

typedef enum {ROULE, ARRET } Etat;

//Définition de la structure de l'objet Voiture

/*===================================================================================================================*/
/*                                 DEFINITION DE LA STRUCTURE D'UNE VOITURE                                          */
/*===================================================================================================================*/


typedef struct {
    int          actif;      /* 1 = présent dans la simulation */
    TypeVehicule type;       /* choisit le type du vehicule */
    Direction    direction;  /* choisit l'orientation de l'image et le sens du déplacement */
    float        x, y;       /* position en pixels (coin haut-gauche du sprite) */
    float        vitesse;    /* pixels par image */
    Etat         etat;       /* roule ou arrêté (feu, piéton, etc.) */
} Vehicule;


/*===================================================================================================================*/
/*                                 FONCTION DE DEPLACEMENT DE LA VOITURE                                             */
/*===================================================================================================================*/

void deplacer_voiture(int *ligne , Uint32 delai , Uint32 *dernier_deplacement)
{
    Uint32 maintenant = SDL_GetTicks();

        if (maintenant - *dernier_deplacement >= delai){
            *ligne = *ligne - 1;
            *dernier_deplacement = maintenant;

            if(*ligne < -1){
                *ligne = 10;
            }
        }
    
    
}

/*===================================================================================================================*/
/*                                      FONCTION D'AFFICHAGE D'UNE VOITURE                                           */
/*===================================================================================================================*/

void affiche_voiture(SDL_Renderer *renderer, SDL_Texture *texture_voiture, int colonne , int ligne )
{
    SDL_Rect dest = { colonne * CELL_SIZE, ligne * CELL_SIZE, CELL_SIZE, CELL_SIZE};
    SDL_RenderCopy(renderer, texture_voiture, NULL, &dest);

}
