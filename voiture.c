#include<stdio.h>
#include<stdlib.h>

#include<SDL2/SDL.h>
#include<math.h>
#include<SDL2/SDL_image.h>
#include "voiture.h"

/*===================================================================================================================*/
/*                                            CHARGEMENT DE LA TEXTURES                                              */
/*===================================================================================================================*/

static SDL_Texture *textures[NB_TYPES][4];

static const char *nom[NB_TYPES] = {
    "voiture_01", "voiture_02", "voiture_03", "voiture_04",
    "voiture_05", "voiture_06", "voiture_07", "voiture_08",
    "voiture_09", "voiture_10", "voiture_11", "voiture_12",
    "voiture_13", "voiture_14", "voiture_15", "voiture_16"
};

static const char *direction_suffixe[4] = {"haut", "droite", "bas", "gauche"};

/*===================================================================================================================*/
/*                                    FONCTION DE CHARGEMENT DE TEXTURE                                              */
/*===================================================================================================================*/

int charger_textures(SDL_Renderer *renderer)
{
    
    char voiture[128];

    //Boucle de chargement de la textures
    for(int t = 0; t < NB_TYPES; t++){
        for(int d = 0; d < 4; d++){

            //Création du nom de chaque voiture
            snprintf(voiture, sizeof(voiture), "véhicule/%s_%s.png", nom[t], direction_suffixe[d]);

            //chargement des textures de chaque voitures
            textures[t][d] = IMG_LoadTexture(renderer, voiture);

            if(textures[t][d] == NULL)
            {
                fprintf(stderr, "Erreur chargement %s : %s", voiture, IMG_GetError());
                return 0;
            }

        }
    }
    return 1;
}

/*===================================================================================================================*/
/*                                    FONCTION DE LIBERATION DE TEXTURES                                             */
/*===================================================================================================================*/


void liberer_textures(void)
{
    for(int t = 0; t < NB_TYPES; t++){
        for(int d = 0; d < 4; d++){
            if(textures[t][d] != NULL){
                SDL_DestroyTexture(textures[t][d]);
            }
        }
    }
}


/*===================================================================================================================*/
/*                                    FONCTION DE CREATION DE LA VOITURE                                             */
/*===================================================================================================================*/

Vehicule voiture_creer(TypeVehicule type, Direction dir, int colonne, int ligne, Uint32 delai)
{
    Vehicule v;
    v.actif = 1;
    v.type = type;
    v.direction = dir;
    v.colonne = colonne;
    v.ligne = ligne;
    v.delai = delai;
    v.dernier_deplacement = SDL_GetTicks();
    v.etat = ROULE;
    return v;

    
}

/*===================================================================================================================*/
/*                                 FONCTION DE DEPLACEMENT DE LA VOITURE                                             */
/*===================================================================================================================*/

void deplacer_voiture(Vehicule *v)
{
    Uint32 maintenant = SDL_GetTicks();
    
        if (maintenant - (*v).dernier_deplacement >= (*v).delai){
            (*v).ligne = (*v).ligne - 1;
            (*v).dernier_deplacement = maintenant;

            if((*v).ligne < -1){
                (*v).ligne = 10;
            }
        }
    
}

/*===================================================================================================================*/
/*                                      FONCTION D'AFFICHAGE D'UNE VOITURE                                           */
/*===================================================================================================================*/

void affiche_voiture(SDL_Renderer *renderer, Vehicule *v)
{
    SDL_Rect dest = { (*v).colonne * CELL_SIZE, (*v).ligne * CELL_SIZE, CELL_SIZE, CELL_SIZE};
    SDL_RenderCopy(renderer, textures[(*v).type][(*v).direction], NULL, &dest);

}
