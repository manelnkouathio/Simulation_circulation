/* Interface.h
    Ce code permet la création de la fenêtre principale du projet en 2d avec les options suivants :

    - Creation de la fenêtre principale
    - Creation du terrain (route, herbes, piéton)
    - Affichage à l'écran
*/


#include<stdio.h>
#include<stdlib.h>

#include<SDL2/SDL.h>
#include<math.h>

#define N 10
#define CELL_SIZE 80


//Fonction de création du cercle principale
void fill_circle(SDL_Renderer *renderer, int cx, int cy, int radius) {
    for (int dy = -radius; dy <= radius; dy++) {
        int dx = (int)sqrt((double)(radius * radius - dy * dy));
        SDL_RenderDrawLine(renderer, cx - dx, cy + dy, cx + dx, cy + dy);
    }
}


int main(int argc, char *argv[])

{
    /*===================================================================================================================*/
    /*                                INITIALISATION DES PARAMETRES D'AFFICHAGE                                          */
    /*===================================================================================================================*/

    //Déclaration des variables de contrôle de la fenêtre et du rendu
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    int statut = EXIT_FAILURE;
    SDL_Event event;
    int continuer = 1;


    //Ininialisation de la SDL
    if(SDL_Init(SDL_INIT_VIDEO) != 0){
        fprintf(stderr, "Erreur SDL_Init : %s", SDL_GetError());
        goto Quit;
    }

    //Création de la fenêtre principale
    window = SDL_CreateWindow("Simulateur", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1200, 800, SDL_WINDOW_SHOWN);
    if(NULL == window){
        fprintf(stderr, "Erreur SDL_CreateWindow : %s\n", SDL_GetError());
        goto Quit;
    }


    //creation du renderer de la simulation
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

    if(NULL == renderer){
        fprintf(stderr, "Erreur SDL_CreateRenderer : %s", SDL_GetError());
        goto Quit;
    }


    /*===================================================================================================================*/
    /*                                                  CREATION DU TERRAIN                                              */
    /*===================================================================================================================*/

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


    //Creation du passage clouté
    for (int i = 3; i<11; i++){

        SDL_Rect passage = {CELL_SIZE * 3 + i * CELL_SIZE/4 + 25, 3 * CELL_SIZE, CELL_SIZE/11, CELL_SIZE * 59/60 };

        SDL_SetRenderDrawColor(renderer, 241, 240, 234, 255);
        SDL_RenderFillRect(renderer, &passage);

    }

    for (int i = 3; i<11; i++){

        SDL_Rect passage = {CELL_SIZE * 3 + i * CELL_SIZE/4 + 25, 6 * CELL_SIZE, CELL_SIZE/11, CELL_SIZE * 59/60 };

        SDL_SetRenderDrawColor(renderer, 241, 240, 234, 255);
        SDL_RenderFillRect(renderer, &passage);

    }

    for (int j = 3; j<11; j++){

        SDL_Rect passage = {6 * CELL_SIZE ,CELL_SIZE * 3 + j * CELL_SIZE/4 + 25, CELL_SIZE * 59/60 , CELL_SIZE/11};

        SDL_SetRenderDrawColor(renderer, 241, 240, 234, 255);
        SDL_RenderFillRect(renderer, &passage);

    }

    for (int j = 3; j<11; j++){

        SDL_Rect passage = {3 * CELL_SIZE ,CELL_SIZE * 3 + j * CELL_SIZE/4 + 25, CELL_SIZE * 59/60 , CELL_SIZE/11};

        SDL_SetRenderDrawColor(renderer, 241, 240, 234, 255);
        SDL_RenderFillRect(renderer, &passage);

    }

    //Affichage du rendue
    SDL_RenderPresent(renderer);

    /*===================================================================================================================*/
    /*                                      Boucle principale de la simulation                                           */
    /*===================================================================================================================*/

    while(continuer){
        SDL_WaitEvent(&event);
        switch (event.type)
        {
        case SDL_QUIT:
            continuer = 0;
            break;
        
        default:
            break;
        }
    }

    statut = EXIT_SUCCESS;
    

    //Vérification en cas d'échec de l'initialisation de la SDL
    Quit:
    if(renderer != NULL){
        SDL_DestroyRenderer(renderer);
    }
    if(window != NULL){
        SDL_DestroyWindow(window);
    }
    SDL_Quit();
    return statut;

}