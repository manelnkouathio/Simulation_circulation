#include<stdio.h>
#include<stdlib.h>

#include<SDL2/SDL.h>
#include<math.h>
#include "voiture.h"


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

void affiche_voiture(SDL_Renderer *renderer, SDL_Texture *texture_voiture, Vehicule *v)
{
    SDL_Rect dest = { (*v).colonne * CELL_SIZE, (*v).ligne * CELL_SIZE, CELL_SIZE, CELL_SIZE};
    SDL_RenderCopy(renderer, texture_voiture, NULL, &dest);

}
