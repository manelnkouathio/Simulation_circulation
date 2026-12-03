#include <stdio.h>
#include <stdlib.h>
#include<SDL2/SDL.h>
#include<math.h>
#include <SDL2/SDL_image.h>

#include "interface.h"
#include "voiture.h"
#define MAX_VEHICULES 20
#define DUREE_TICKS 500

/*===================================================================================================================*/
/*                              FONCTION D'AJOUT DES VOITURES DANS LA SIMULATION                                     */
/*===================================================================================================================*/


void ajouter_voiture(Vehicule tab[], TypeVehicule type, Direction dir, int colonne, int ligne)
{
    for (int i = 0; i < MAX_VEHICULES; i++) {
                    if (!tab[i].actif) {
                        tab[i] = voiture_creer(type, dir, colonne, ligne, DUREE_TICKS);
                        break;
                    }  
                }  
}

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

    //Creation de l'objet voiture
    Vehicule Vehicules[MAX_VEHICULES] = {0};

    //Initialisation de la voiture
    IMG_Init(IMG_INIT_PNG);

    //Paramètre de création des voitures pour les tests
    Vehicules[0] = voiture_creer(VOITURE_08, HAUT, 5, 9, 500);


    //Creation du tick de déplacement
    Uint32 dernier_tick = SDL_GetTicks();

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
    
    //Chargement des textures de la voitures
    if(!charger_textures(renderer)){
    goto Quit;}
    

    /*===================================================================================================================*/
    /*                                      Boucle principale de la simulation                                           */
    /*===================================================================================================================*/

          while (continuer) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                continuer = 0;
            }

            //Button pour creer des voitures
            if (event.type == SDL_KEYDOWN && event.key.repeat == 0)
            {
                if(event.key.keysym.sym == SDLK_a){
                    ajouter_voiture(Vehicules, VOITURE_13, GAUCHE, 9, 4);
                }
                if(event.key.keysym.sym == SDLK_z){
                    ajouter_voiture(Vehicules, VOITURE_14, GAUCHE, 9, 4);
                }
                if(event.key.keysym.sym == SDLK_e){
                    ajouter_voiture(Vehicules, VOITURE_15, GAUCHE, 9, 4);
                }
                if(event.key.keysym.sym == SDLK_r){
                    ajouter_voiture(Vehicules, VOITURE_16, GAUCHE, 9, 4);
                }
                if(event.key.keysym.sym == SDLK_t){
                    ajouter_voiture(Vehicules, VOITURE_05, DROITE, 0, 5);
                }
                if(event.key.keysym.sym == SDLK_y){
                    ajouter_voiture(Vehicules, VOITURE_06, DROITE, 0, 5);
                }
                if(event.key.keysym.sym == SDLK_u){

                    ajouter_voiture(Vehicules, VOITURE_08, DROITE, 0, 5);
                }
                if(event.key.keysym.sym == SDLK_i){

                    ajouter_voiture(Vehicules, VOITURE_07, DROITE, 0, 5);
                }
                if(event.key.keysym.sym == SDLK_o){
                 
                    ajouter_voiture(Vehicules, VOITURE_01, HAUT, 5, 9);
                }
                if(event.key.keysym.sym == SDLK_p){
                 
                    ajouter_voiture(Vehicules, VOITURE_02, HAUT, 5, 9);
                }
                if(event.key.keysym.sym == SDLK_q){
                 
                    ajouter_voiture(Vehicules, VOITURE_03, HAUT, 5, 9);
                }
                if(event.key.keysym.sym == SDLK_s){
                 
                    ajouter_voiture(Vehicules, VOITURE_04, HAUT, 5, 9);
                }
                 if(event.key.keysym.sym == SDLK_d){
                 
                    ajouter_voiture(Vehicules, VOITURE_09, BAS, 4, 0);
                }
                if(event.key.keysym.sym == SDLK_f){
                 
                    ajouter_voiture(Vehicules, VOITURE_10, BAS, 4, 0);
                }
                if(event.key.keysym.sym == SDLK_g){
                 
                    ajouter_voiture(Vehicules, VOITURE_11, BAS, 4, 0);
                }
                if(event.key.keysym.sym == SDLK_h){
                 
                    ajouter_voiture(Vehicules, VOITURE_12, BAS, 4, 0);
                }
            
            }     
               
        }          

    //Fonction de déplacement de la machine
    if(SDL_GetTicks() - dernier_tick >= DUREE_TICKS) {
        dernier_tick += DUREE_TICKS;

        for (int i = 0; i < MAX_VEHICULES; i++) {
            if (Vehicules[i].actif) {
                deplacer_voiture(&Vehicules[i]);
            }
        }
    }

        dessiner_terrain(renderer);   // redessine à chaque image
        
        for (int i = 0; i < MAX_VEHICULES; i++) {
        if (Vehicules[i].actif) {
        affiche_voiture(renderer, &Vehicules[i]);
        }
        }

        SDL_RenderPresent(renderer);  // affiche le résultat

        
    }

    statut = EXIT_SUCCESS;  

    //Vérification en cas d'échec de l'initialisation de la SDL
    Quit:
    liberer_textures();

    if(renderer != NULL){
        SDL_DestroyRenderer(renderer);
    }
    
    if(window != NULL){
        SDL_DestroyWindow(window);
    }
    
    SDL_Quit();
    return statut;

}