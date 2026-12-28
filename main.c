#include <stdio.h>
#include <stdlib.h>
#include<SDL2/SDL.h>
#include<math.h>
#include <SDL2/SDL_image.h>
#include <time.h>

//importation des différents fichiers
#include "interface.h"
#include "voiture.h"
#include "menu.h"
#include "occupation.h"
#include "thread_vehicule.h"
#include "solution1_semaphore.h"
#include "solution2_HoldAndWait.h"
#include "solution3_banquier.h"
#include "detection_interblocage.h"
#include "solution4_correction.h"

#define DUREE_TICKS 300

//Variable de test sur la fonction lancement :
static int isLancement = 0;

typedef struct 
{
    Vehicule *vehicules;
    Etat *etat_global;
    int *tick;
} ContexteSimulation;

static ThreadVehicule threads_vehicules[MAX_VEHICULES];
static ContexteSimulation contexte_simulation = {NULL, NULL, NULL};

/*===================================================================================================================*/
/*                                         FONCTION DE DEFINITION DES ETATS                                          */
/*===================================================================================================================*/

void definir_etat(Vehicule tab[], Etat etat)
{
    for (int i = 0; i < MAX_VEHICULES; i++) {
        if (tab[i].actif) tab[i].etat = etat;
    }
}

/*=====================================*/

static void *routine_vehicule(ThreadVehicule *tv, void *contexte)
{
    ContexteSimulation *ctx = (ContexteSimulation *)contexte;
    int i = (*tv).indice;
    int dernier_tick;

    simulation_verrouiller();

    dernier_tick = *ctx->tick;

    while (!(*tv).arret_demande)
    {
        while (!(*tv).arret_demande && (*ctx->etat_global != ROULE || *ctx->tick == dernier_tick))
        {
            simulation_attendre();
        }

        if ((*tv).arret_demande)
        {
            break;
        }

        if (!ctx->vehicules[i].actif)
        {
            break;
        }

        dernier_tick = *ctx->tick;

        tenter_deplacement((*ctx).vehicules, i);

        if (!ctx->vehicules[i].actif)
        {
            break;
        }
    }

    simulation_deverrouiller();
    return NULL;
}

static void arreter_tous_les_threads(void)
{
    for (int i = 0; i < MAX_VEHICULES; i++)
    {
        if (threads_vehicules[i].lance)
        {
            thread_vehicule_demander_arret(&threads_vehicules[i]);
        }
    }

    for (int i = 0; i < MAX_VEHICULES; i++)
    {
        if (threads_vehicules[i].lance)
        {
            thread_vehicule_joindre(&threads_vehicules[i]);
        }
    }
}

static void recolter_threads(void)
{
    for (int i = 0; i < MAX_VEHICULES; i++)
    {
        if (threads_vehicules[i].lance &&
            thread_vehicule_est_termine(&threads_vehicules[i]))
        {
            thread_vehicule_joindre(&threads_vehicules[i]);
        }
    }
}

/*===================================================================================================================*/
/*                              FONCTION D'AJOUT DES VOITURES DANS LA SIMULATION                                     */
/*===================================================================================================================*/

void ajouter_voiture(Vehicule tab[], TypeVehicule type, Direction dir, int colonne, int ligne)
{

    recolter_threads();

    simulation_verrouiller();

    if (!occupation_case_libre(colonne, ligne)) 
    {
        simulation_deverrouiller();
        return;
    }


    for (int i = 0; i < MAX_VEHICULES; i++) {
                    if (!tab[i].actif && !threads_vehicules[i].lance) {
                        tab[i] = voiture_creer(type, dir, colonne, ligne, DUREE_TICKS);
                        occupation_placer(colonne, ligne, i);

                        if (!thread_vehicule_lancer(&threads_vehicules[i], i, routine_vehicule, &contexte_simulation))
                        {
                            tab[i].actif = 0;
                            occupation_liberer(colonne, ligne);
                        }
                        break;
                    }  
                }  

    simulation_deverrouiller();
}
/*===================================================================================================================*/
/*                                         FONCTION DE DEFINITION DES ETATS           ,                              */
/*===================================================================================================================*/

void lancement_interblocage1(Vehicule Vehicules[])
{
    ajouter_voiture(Vehicules, VOITURE_02, HAUT, 5, 9);
    ajouter_voiture(Vehicules, VOITURE_14, GAUCHE, 9, 4);
    ajouter_voiture(Vehicules, VOITURE_10, BAS, 4, 0);
    ajouter_voiture(Vehicules, VOITURE_06, DROITE, 0, 5);
}

void lancement_interblocage2(Vehicule Vehicules[])
{
    ajouter_voiture(Vehicules, VOITURE_03, HAUT, 5, 9);
    ajouter_voiture(Vehicules, VOITURE_07, DROITE, 0, 5);
    ajouter_voiture(Vehicules, VOITURE_11, BAS, 4, 0);
    ajouter_voiture(Vehicules, VOITURE_15, GAUCHE, 9, 4);
}

void lancement_interblocage3(Vehicule Vehicules[])
{
   ajouter_voiture(Vehicules, VOITURE_12, BAS, 4, 0);
   ajouter_voiture(Vehicules, VOITURE_04, HAUT, 5, 9);
   ajouter_voiture(Vehicules, VOITURE_08, DROITE, 0, 5);
   ajouter_voiture(Vehicules, VOITURE_16, GAUCHE, 9, 4);
}

/*===================================================================================================================*/
/*                                                 FONCTION REPLAY                                                   */
/*===================================================================================================================*/

void reinitialiser_simulation(Vehicule tab[])
{

    arreter_tous_les_threads();

    for (int i = 0; i < MAX_VEHICULES; i++) {
        tab[i].actif = 0;
    }
    occupation_init();
    anneau_init();
    reinitialiser_correction();

    //reinitialisation de dispo
    anneau_init2();

    isLancement = 0;
}

/*===================================================================================================================*/
/*                              FONCTION DE GENERATION DES VOITURES ALEATOIRES                                       */
/*===================================================================================================================*/

void generation_voiture(Vehicule Vehicules[]){
    int seed = rand() % 60;   
    switch (seed)
    {
    case 0:
        ajouter_voiture(Vehicules, VOITURE_01, HAUT, 5, 9);
        break;
    case 1:
        ajouter_voiture(Vehicules, VOITURE_02, HAUT, 5, 9);
        break;
    case 2:
        ajouter_voiture(Vehicules, VOITURE_03, HAUT, 5, 9);
        break;
    case 3:
        ajouter_voiture(Vehicules, VOITURE_04, HAUT, 5, 9);
        break;
    case 4:
        ajouter_voiture(Vehicules, VOITURE_05, DROITE, 0, 5);
        break;
    case 5:
        ajouter_voiture(Vehicules, VOITURE_06, DROITE, 0, 5);
        break;
    case 6:
        ajouter_voiture(Vehicules, VOITURE_07, DROITE, 0, 5);
        break;
    case 7:
        ajouter_voiture(Vehicules, VOITURE_08, DROITE, 0, 5);
        break;
    case 8:
        ajouter_voiture(Vehicules, VOITURE_09, BAS, 4, 0);
        break;
    case 9:
        ajouter_voiture(Vehicules, VOITURE_10, BAS, 4, 0);
        break;
    case 10:
        ajouter_voiture(Vehicules, VOITURE_11, BAS, 4, 0);
        break;
    case 11:
        ajouter_voiture(Vehicules, VOITURE_12, BAS, 4, 0);
        break;
    case 12:
        ajouter_voiture(Vehicules, VOITURE_13, GAUCHE, 9, 4);
        break;
    case 13:
        ajouter_voiture(Vehicules, VOITURE_14, GAUCHE, 9, 4);
        break;
    case 14:
        ajouter_voiture(Vehicules, VOITURE_15, GAUCHE, 9, 4);
        break;
    case 15:
        ajouter_voiture(Vehicules, VOITURE_16, GAUCHE, 9, 4);
        break;
    
    default:
        break;
    }
}

/*===================================================================================================================*/
/*                                                   FONCTION MAIN                                                   */
/*===================================================================================================================*/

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

    //Définition des états globales
    Etat etat_global = ARRET; 
    definir_etat(Vehicules, etat_global);

    //Creation du tick de déplacement
    Uint32 dernier_tick = SDL_GetTicks();

    //variable d'état de l'interblocage (recalculée à chaque image dans la boucle)
    int interblocage_detecte = 0;
    int tick = 0;

    //
    if (!simulation_sync_init())
    {
        fprintf(stderr, "Erreur initialisation synchronisation\n");
        return EXIT_FAILURE;
    }

    contexte_simulation.vehicules = Vehicules;
    contexte_simulation.etat_global = &etat_global;
    contexte_simulation.tick = &tick;

    //Ininialisation de la SDL
    if(SDL_Init(SDL_INIT_VIDEO) != 0){
        fprintf(stderr, "Erreur SDL_Init : %s", SDL_GetError());
        goto Quit;
    }

    //Initialisation du génerateurs
    srand(time(NULL));

    //initialisation des cases d'occupations
    occupation_init();

    //initialisation de l'anneau pour la solution 2
    anneau_init2();

    //initialisation de l'anneau
    anneau_init();
    anneau_set_actif(0);
    anneau_set_actif2(0);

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

    //Initialisation du menu
    menu_init();
    
    //Initialisation de la vitesse
    int vitesse = 6;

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
            
            //fonction d'appel des boutons du menu
            if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
                int r = menu_clic(event.button.x, event.button.y);
                if (r == -2) 
                {
                    reinitialiser_simulation(Vehicules);
                    etat_global = ARRET;
                    interblocage_detecte = 0;
                }

                //Appel des boutons de variables et constantes
                if (r == 1){
                    simulation_verrouiller();
                    etat_global = ROULE;
                    simulation_reveiller();
                    simulation_deverrouiller();
                }
                if (r == 0)
                {
                    simulation_verrouiller();
                    etat_global = ARRET;
                    simulation_reveiller();
                    simulation_deverrouiller();
                }
                if (r == 2 && vitesse>1) vitesse--;
                if (r == 3 && vitesse < 10) vitesse++; 
                if (r == LANCEMENT_ALEATOIRE) isLancement = 1;

                //Appel des boutons de lancement de l'interblocage
                if (r == INTERBLOCAGE_1) lancement_interblocage1(Vehicules);
                if (r == INTERBLOCAGE_2) lancement_interblocage2(Vehicules);
                if (r == INTERBLOCAGE_3) lancement_interblocage3(Vehicules);

                simulation_verrouiller();
                //Appel des boutons d'activation et désactivation de la solution
                if (r == ACTIVER_SOLUTION_1)
                {
                    anneau_set_actif(1);
                     anneau_set_actif2(0);
                     reinitialiser_correction();
                     banquier_set_actif(0);
                } 
                if (r == DESACTIVER_SOLUTION_1)
                {
                    anneau_set_actif(0);
                    anneau_set_actif2(0);
                    banquier_set_actif(0);
                } 

                if (r == ACTIVER_SOLUTION_2)
                {
                    anneau_set_actif2(1);
                    anneau_set_actif(0);
                    banquier_set_actif(0);
                    reinitialiser_correction();
                } 
                if (r == DESACTIVER_SOLUTION_2) 
                {
                    anneau_set_actif2(0);
                    anneau_set_actif(0);
                    banquier_set_actif(0);
                }
                if (r == ACTIVER_SOLUTION_3)
                {
                    banquier_set_actif(1);
                    anneau_set_actif2(0);
                    anneau_set_actif(0);
                    reinitialiser_correction();
                } 
                if (r == DESACTIVER_SOLUTION_3) 
                {
                    banquier_set_actif(0);
                    anneau_set_actif2(0);
                    anneau_set_actif(0);
                }
                if (r == DECLENCHER_CORRECTION)
                {
                    anneau_set_actif2(0);
                    anneau_set_actif(0);
                    banquier_set_actif(0);
                    demander_correction();
                }

                simulation_deverrouiller();
            }
               
        }          

        Uint32 duree = 1100 - vitesse * 100;

    //Fonction de déplacement de la machine
    if(etat_global == ROULE){
        if(SDL_GetTicks() - dernier_tick >= duree) {
            dernier_tick = SDL_GetTicks();
            
            simulation_verrouiller();
            appliquer_correction_si_demandee(Vehicules, MAX_VEHICULES);
            (*contexte_simulation.tick)++;
            simulation_reveiller();
            simulation_deverrouiller();

            //Generation alléatoire d'un véhicules
             if(isLancement){
                for (int i = rand() % 3; i >= 0; i--)
                    generation_voiture(Vehicules);
            }
        }
    }
    else {
        
    dernier_tick = SDL_GetTicks();   /* évite que les voitures se précipitent à la reprise */
    }

        dessiner_terrain(renderer);   // redessine à chaque image

        simulation_verrouiller();

        //Fonction d'affichage des voitures
        for (int i = 0; i < MAX_VEHICULES; i++) {
        if (Vehicules[i].actif) {
            affiche_voiture(renderer, &Vehicules[i]);
            }
        }

        //Apell de détection de l'interblocage
        interblocage_detecte = detecter_interblocage(Vehicules, MAX_VEHICULES);

        //Fonction d'affichage du menu
        menu_afficher(renderer, vitesse, interblocage_detecte);

        simulation_deverrouiller();

        SDL_RenderPresent(renderer);  // affiche le résultat

        recolter_threads();
    }

    statut = EXIT_SUCCESS;  

    //Vérification en cas d'échec de l'initialisation de la SDL
    Quit:
    arreter_tous_les_threads();
    liberer_textures();

    if(renderer != NULL){
        SDL_DestroyRenderer(renderer);
    }
    
    if(window != NULL){
        SDL_DestroyWindow(window);
    }
    menu_quitter();
    anneau_detruire();

    simulation_sync_detruire();
    
    SDL_Quit();
    return statut;
}
