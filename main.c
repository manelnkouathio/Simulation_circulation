#include <stdio.h>
#include <stdlib.h>


#include<SDL2/SDL.h>
#include<math.h>
#include <SDL2/SDL_image.h>

#include "interface.h"
#include "voiture.h"

int main()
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
    SDL_Texture *texture_voiture = NULL;

    //Paramètre de déplacement du véhicule pour un exemple
    Vehicule v = voiture_creer(VOITURE_05, HAUT, 5, 9, 500);


    //Ininialisation de la SDL
    if(SDL_Init(SDL_INIT_VIDEO) != 0){
        fprintf(stderr, "Erreur SDL_Init : %s", SDL_GetError());
        goto Quit;
    }


    IMG_Init(IMG_INIT_PNG);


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

    texture_voiture = IMG_LoadTexture(renderer, "véhicule/voiture_02_rouge_haut.png");
    
    if(texture_voiture == NULL)
    {
        fprintf(stderr, "Erreur texture : %s\n", IMG_GetError());
        goto Quit;
    }


    /*===================================================================================================================*/
    /*                                      Boucle principale de la simulation                                           */
    /*===================================================================================================================*/

      while(continuer){
        while(SDL_PollEvent(&event)){
            if(event.type == SDL_QUIT){
                continuer = 0;
            }
        }

        deplacer_voiture(&v);

        dessiner_terrain(renderer);   // redessine à chaque image

        affiche_voiture(renderer, texture_voiture, &v);

        SDL_RenderPresent(renderer);  // affiche le résultat

        
    }

    statut = EXIT_SUCCESS;  

    //Vérification en cas d'échec de l'initialisation de la SDL
    Quit:
    if(renderer != NULL){
        SDL_DestroyRenderer(renderer);
    }
    if(texture_voiture != NULL){
        SDL_DestroyTexture(texture_voiture);
    }
    if(window != NULL){
        SDL_DestroyWindow(window);
    }
    
    SDL_Quit();
    return statut;

}


