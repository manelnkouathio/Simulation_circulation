/* Interface.c
    Ce code permet la création de la fenêtre principale du projet en 2d avec les options suivants :

    - Creation de la fenêtre principale
    - Creation du terrain (route, herbes...)
    - Affichage à l'écran
*/


#include <SDL2/SDL.h>
#include <math.h>
#include "interface.h"

/*===================================================================================================================*/
/*                                      FONCTION DE CREATION DU CERCLE PRINCIPAL                                     */
/*===================================================================================================================*/
void fill_circle(SDL_Renderer *renderer, int cx, int cy, int radius) {
    for (int dy = -radius; dy <= radius; dy++) {
        int dx = (int)sqrt((double)(radius * radius - dy * dy));
        SDL_RenderDrawLine(renderer, cx - dx, cy + dy, cx + dx, cy + dy);
    }
}


/*===================================================================================================================*/
/*                                       FONCTION DE CREATION DU TERRAIN                                             */
/*===================================================================================================================*/
void dessiner_terrain(SDL_Renderer *renderer){
     

    //Creation de fond vert
    for(int i = 0; i <  N; i++){
        for(int j= 0; j < N; j++){
        
            SDL_Rect cell = {i * CELL_SIZE, j * CELL_SIZE, CELL_SIZE, CELL_SIZE};

            SDL_SetRenderDrawColor(renderer, 58, 90, 64, 255);
            SDL_RenderFillRect(renderer, &cell);
            SDL_SetRenderDrawColor(renderer, 45, 72, 50, 255);
            SDL_RenderDrawRect(renderer, &cell);

        }
    }

    /*Creation de la route pincipale */

    //Creation de la partie horizontale
    for (int i = 4; i< 6; i++){
        for(int j= 0; j < N; j++){

            SDL_Rect route = {i * CELL_SIZE, j * CELL_SIZE, CELL_SIZE, CELL_SIZE};

            SDL_SetRenderDrawColor(renderer, 60, 60, 60, 255);
            SDL_RenderFillRect(renderer, &route);
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            SDL_RenderDrawRect(renderer, &route);
        }
    }

    //Creation de la partie Verticale
    for (int i = 0; i< N; i++){
        for(int j= 4; j < 6; j++){

            SDL_Rect route = {i * CELL_SIZE, j * CELL_SIZE, CELL_SIZE, CELL_SIZE};

            SDL_SetRenderDrawColor(renderer, 60, 60, 60, 255);
            SDL_RenderFillRect(renderer, &route);
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            SDL_RenderDrawRect(renderer, &route);
        }
    }

    //Creation du rond point
    SDL_SetRenderDrawColor(renderer, 149, 165, 166, 255);
    fill_circle(renderer, CELL_SIZE * 5, CELL_SIZE * 5, 25);
    SDL_SetRenderDrawColor(renderer, 46, 204, 113, 255);
    fill_circle(renderer, CELL_SIZE * 5, CELL_SIZE * 5, 20);

    //Creation du passage clouté (cote nord)
    for (int i = 3; i<11; i++){

        SDL_Rect passage = {CELL_SIZE * 3 + i * CELL_SIZE/4 + 25, 3 * CELL_SIZE, CELL_SIZE/11, CELL_SIZE * 59/60 };

        SDL_SetRenderDrawColor(renderer, 241, 240, 234, 255);
        SDL_RenderFillRect(renderer, &passage);

    }

    //Creation du passage clouté (cote sud)
    for (int i = 3; i<11; i++){

        SDL_Rect passage = {CELL_SIZE * 3 + i * CELL_SIZE/4 + 25, 6 * CELL_SIZE, CELL_SIZE/11, CELL_SIZE * 59/60 };

        SDL_SetRenderDrawColor(renderer, 241, 240, 234, 255);
        SDL_RenderFillRect(renderer, &passage);

    }

    //Creation du passage clouté (cote est)
    for (int j = 3; j<11; j++){

        SDL_Rect passage = {6 * CELL_SIZE ,CELL_SIZE * 3 + j * CELL_SIZE/4 + 25, CELL_SIZE * 59/60 , CELL_SIZE/11};

        SDL_SetRenderDrawColor(renderer, 241, 240, 234, 255);
        SDL_RenderFillRect(renderer, &passage);

    }

    //Creation du passage clouté (cote ouest)
    for (int j = 3; j<11; j++){

        SDL_Rect passage = {3 * CELL_SIZE ,CELL_SIZE * 3 + j * CELL_SIZE/4 + 25, CELL_SIZE * 59/60 , CELL_SIZE/11};

        SDL_SetRenderDrawColor(renderer, 241, 240, 234, 255);
        SDL_RenderFillRect(renderer, &passage);

    }

}

