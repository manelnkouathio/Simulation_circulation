/*
    main.c
    Point d'entree principal de la simulation de circulation avec SDL2 et pthreads.
    Il gere la fenetre, la boucle d'evenements, le lancement des scenarios d'interblocage,
    l'activation des solutions et la synchronisation des threads vehicules.
*/

//Importation des bibliothèques
#include <stdio.h>
#include <stdlib.h>
#include<SDL2/SDL.h>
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
#include "pieton.h"

//Variable de test sur la fonction lancement :
static int isLancement = 0;

//structure contenant le contexte de la simulation
typedef struct 
{
    Vehicule *vehicules;
    Etat *etat_global;
    int *tick;
} ContexteSimulation;

//tableau contenant les informations de gestion des threads
static ThreadVehicule threads_vehicules[MAX_VEHICULES];

//contexte commun transmis aux threads
static ContexteSimulation contexte_simulation = {NULL, NULL, NULL};

/*===================================================================================================================*/
/*                                         FONCTION DE ROUTINE DES THREADS                                           */
/*===================================================================================================================*/

static void *routine_vehicule(ThreadVehicule *tv, void *contexte)
{
    //Recuperation du contexte
    ContexteSimulation *ctx = (ContexteSimulation *)contexte;

    //memorise le dernier tick et l'indice du véhicule dans le tableau
    int i = (*tv).indice;
    int dernier_tick;

    //on entre dans la section critique
    simulation_verrouiller();

    //mémorisation de la valeur actuelle du tick
    dernier_tick = *ctx->tick;

    //boucle principale du thread
    while (!(*tv).arret_demande)
    {
        while (!(*tv).arret_demande && (*ctx->etat_global != ROULE || *ctx->tick == dernier_tick))
        {
            //le vehicule attend tant que le compteur n'a pas changé ou si l'état global est en arret
            simulation_attendre();
        }

        //vérification de la demande d'arret
        if ((*tv).arret_demande)
        {
            break;
        }

        //vérification de l'activité du véhicule
        if (!(*ctx).vehicules[i].actif)
        {
            break;
        }

        //mis à jour du tick
        dernier_tick = *ctx->tick;

        //déplacement du tick
        tenter_deplacement((*ctx).vehicules, i);

        //revérification de l'activité du véhicule
        if (!(*ctx).vehicules[i].actif)
        {
            break;
        }
    }

    //sortir de la section critique
    simulation_deverrouiller();
    return NULL;
}

/*===================================================================================================================*/
/*                                            FONCTION D'ARRET DES THREADS                                           */
/*===================================================================================================================*/

static void arreter_tous_les_threads(void)
{
    //boucle de demande d'arret de chaque threads
    for (int i = 0; i < MAX_VEHICULES; i++)
    {
        if (threads_vehicules[i].lance)
        {
            thread_vehicule_demander_arret(&threads_vehicules[i]);
        }
    }

    //boucle d'attente de la fin effectifs de chaque threads
    for (int i = 0; i < MAX_VEHICULES; i++)
    {
        if (threads_vehicules[i].lance)
        {
            thread_vehicule_joindre(&threads_vehicules[i]);
        }
    }
}

/*===================================================================================================================*/
/*                                    FONCTION DE RECOLTE DES THREADS TERMINER                                       */
/*===================================================================================================================*/

static void recolter_threads(void)
{
    //libere les emplacements des threads deja termines avec pthread_join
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

    //recuperation des threads déjà terminée afin de recuperer leurs emplacements
    recolter_threads();

    //on entre dans la section critique
    simulation_verrouiller();

    //vérification de si la case de départ est libre
    if (!occupation_case_libre(colonne, ligne)) 
    {
        simulation_deverrouiller();
        return;
    }

    //fonction de recherche d'un emplacement disponible ou aucun véhicule n'est actifs et aucun threads n'est lancé
    for (int i = 0; i < MAX_VEHICULES; i++) {
        if (!tab[i].actif && !threads_vehicules[i].lance)
        {   
            //creation de la voiture
            tab[i] = voiture_creer(type, dir, colonne, ligne);

            //on indique que la case est maintenant occupé
            occupation_placer(colonne, ligne, i);

            //lancement du threads associé au véhicule  
            if (!thread_vehicule_lancer(&threads_vehicules[i], i, routine_vehicule, &contexte_simulation))
            {
                tab[i].actif = 0;
                occupation_liberer(colonne, ligne);
            }
        break;
        }  
    }  

    //sorti de la section critique
    simulation_deverrouiller();
}
/*===================================================================================================================*/
/*                                    FONCTION DE LANCEMENT INTERBLOCAGE 1                                           */
/*===================================================================================================================*/

void lancement_interblocage1(Vehicule Vehicules[])
{
    ajouter_voiture(Vehicules, VOITURE_02, HAUT, 5, 9);
    ajouter_voiture(Vehicules, VOITURE_14, GAUCHE, 9, 4);
    ajouter_voiture(Vehicules, VOITURE_10, BAS, 4, 0);
    ajouter_voiture(Vehicules, VOITURE_06, DROITE, 0, 5);
}

/*===================================================================================================================*/
/*                                    FONCTION DE LANCEMENT INTERBLOCAGE 2                                           */
/*===================================================================================================================*/

void lancement_interblocage2(Vehicule Vehicules[])
{
    ajouter_voiture(Vehicules, VOITURE_03, HAUT, 5, 9);
    ajouter_voiture(Vehicules, VOITURE_07, DROITE, 0, 5);
    ajouter_voiture(Vehicules, VOITURE_11, BAS, 4, 0);
    ajouter_voiture(Vehicules, VOITURE_15, GAUCHE, 9, 4);
}

/*===================================================================================================================*/
/*                                    FONCTION DE LANCEMENT INTERBLOCAGE 3                                           */
/*===================================================================================================================*/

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
    //arrete proprement tous les threads vehicules en cours
    arreter_tous_les_threads();

    //desactive tous les vehicules du tableau
    for (int i = 0; i < MAX_VEHICULES; i++) {
        tab[i].actif = 0;
        tab[i].passage_reserve = -1;
    }

    //reinitialise les pietons, les feux et le verrou
    pietons_reinitialiser();

    //reinitialise la grille d'occupation, le semaphore et la correction
    occupation_init();
    anneau_init();
    reinitialiser_correction();

    //reinitialisation de dispo
    anneau_init2();

    //desactive la generation aleatoire
    isLancement = 0;
}

/*===================================================================================================================*/
/*                              FONCTION DE GENERATION DES VOITURES ALEATOIRES                                       */
/*===================================================================================================================*/

void generation_voiture(Vehicule Vehicules[]){
    //tire un nombre aleatoire pour faire apparaitre un vehicule (probabilite 16/60)
    int seed = rand() % 60;   
    switch (seed)
    {
    //entree sud (vers le haut)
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
    //entree ouest (vers la droite)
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
    //entree nord (vers le bas)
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
    //entree est (vers la gauche)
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

    //Creation du tick de déplacement
    Uint32 dernier_tick = SDL_GetTicks();

    //variable d'état de l'interblocage (recalculée à chaque image dans la boucle)
    int interblocage_detecte = 0;
    int tick = 0;

    //initialisation de la syncrhonisation
    if (!simulation_sync_init())
    {
        fprintf(stderr, "Erreur initialisation synchronisation\n");
        return EXIT_FAILURE;
    }

    //transfert des adresses important au contexte partagé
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

    //initialisation des pietons, des feux et du verrou
    pietons_reinitialiser();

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

    //Chargement de l'image du piéton
    if(!charger_texture_pieton(renderer)){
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
                //touche V pour afficher ou masquer le visuel du rond-point
                if(event.key.keysym.sym == SDLK_v){
                    basculer_affichage_rond_point();
                }
            }  
            
            //fonction d'appel des boutons du menu
            if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
                int r = menu_clic(event.button.x, event.button.y);
                if (r == -2) 
                {
                    reinitialiser_simulation(Vehicules);
                    tick = 0;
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
                if (r == DESACTIVER_SOLUTION_1 || r == DESACTIVER_SOLUTION_2 || r == DESACTIVER_SOLUTION_3)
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
                if (r == ACTIVER_SOLUTION_3)
                {
                    banquier_set_actif(1);
                    anneau_set_actif2(0);
                    anneau_set_actif(0);
                    reinitialiser_correction();
                } 
                if (r == DECLENCHER_CORRECTION)
                {
                    anneau_set_actif2(0);
                    anneau_set_actif(0);
                    banquier_set_actif(0);
                    demander_correction();
                }

                //bouton unique : active tout (pietons + feux + verrou) ou desactive tout
                if (r == TOGGLE_PIETONS)
                {
                    if (pietons_est_actif())
                    {
                        pietons_desactiver();
                        for (int i = 0; i < MAX_VEHICULES; i++)
                        {
                            Vehicules[i].passage_reserve = -1;
                        }
                    }
                    else
                    {
                        pietons_activer();
                    }
                }

                simulation_deverrouiller();
            }
               
        }          

        //calcul de la duree d'un tick en ms selon la vitesse choisie
        Uint32 duree = 1100 - vitesse * 100;

    //Fonction de déplacement de la machine
    if(etat_global == ROULE){
        if(SDL_GetTicks() - dernier_tick >= duree) {
            dernier_tick = SDL_GetTicks();
            
            simulation_verrouiller();
            appliquer_correction_si_demandee(Vehicules, MAX_VEHICULES);
            (*contexte_simulation.tick)++;

            //mise a jour des feux et des pietons si l'ensemble est active
            if (pietons_est_actif())
            {
                pietons_maj_feux(*contexte_simulation.tick);

                if (rand() % 4 == 0)
                {
                    pietons_ajouter_aleatoire();
                }

                pietons_avancer();
            }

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

        //entrer dans la section critique
        simulation_verrouiller();

        //Fonction d'affichage des feux de signalisation
        afficher_feux(renderer);

        //Fonction d'affichage des voitures
        for (int i = 0; i < MAX_VEHICULES; i++) {
        if (Vehicules[i].actif) {
            affiche_voiture(renderer, &Vehicules[i]);
            }
        }

        //Fonction d'affichage des piétons
        afficher_pietons(renderer);

        //Apell de détection de l'interblocage
        interblocage_detecte = detecter_interblocage(Vehicules, MAX_VEHICULES);

        //Fonction d'affichage du menu
        menu_afficher(renderer, vitesse, interblocage_detecte, tick);

        //sortir de la section critique
        simulation_deverrouiller();

        SDL_RenderPresent(renderer);  // affiche le résultat

        recolter_threads();
    }

    statut = EXIT_SUCCESS;  

    //Vérification en cas d'échec de l'initialisation de la SDL et liberation des ressources
    Quit:
    //arret des threads et liberation des textures
    arreter_tous_les_threads();
    pietons_reinitialiser();
    liberer_texture_pieton();
    liberer_textures();

    //destruction du renderer et de la fenetre SDL
    if(renderer != NULL){
        SDL_DestroyRenderer(renderer);
    }
    
    if(window != NULL){
        SDL_DestroyWindow(window);
    }

    //liberation du menu, du semaphore, des outils de synchronisation et fermeture de la SDL
    menu_quitter();
    anneau_detruire();

    simulation_sync_detruire();
    
    SDL_Quit();
    return statut;
}
