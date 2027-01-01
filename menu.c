/*
    menu.c
    Ce code permet la création du menu de configuration du projet en 2d avec les options suivants :
    - Creation de la fenêtre de menu
    - Creation des bouttons de configuration
*/

#include <stdio.h>
#include <stdlib.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include "menu.h"
#include "solution1_semaphore.h"
#include "solution2_HoldAndWait.h"
#include "solution3_banquier.h"
#include "solution4_correction.h"
#include "pieton.h"

//variable d'affichage de l'interblocage
static char interblocage[32];

//Creation des constantes du menu
#define MENU_X 800
#define MENU_L 400
#define MENU_H 800

//Creation des variable de police d'écriture
static TTF_Font *police_titre = NULL;
static TTF_Font *police_bouton = NULL;
static TTF_Font *police_solution = NULL;

//creation du rectangle pour le boutton de lancement
static SDL_Rect btn_lancement = {820, 76, 360, 40};

//creation du rectangle pour les bouttons play, stop et replay
static SDL_Rect btn_play = {820, 124, 110, 40};
static SDL_Rect btn_stop = {945, 124, 110, 40};
static SDL_Rect btn_replay = {1070, 124, 110, 40};

//Creation des bouttons d'ajout de vitesse et de retranchement
static SDL_Rect btn_moins = {820, 172, 50, 40};
static SDL_Rect zone_vitesse = {880, 172, 240, 40};
static SDL_Rect btn_plus = {1130, 172, 50, 40};

//zone d'affichage du compteur de ticks
static SDL_Rect zone_tick = {820, 220, 360, 40};

//creation du boutons de l'interblocage
static SDL_Rect btn_interblocage_1 = {820, 310, 110, 40};
static SDL_Rect btn_interblocage_2 = {945, 310, 110, 40};
static SDL_Rect btn_interblocage_3 = {1070, 310, 110, 40};

//Creation des boutons de la solution 1
static SDL_Rect btn_activerSol_1 = {820, 400, 170, 40};
static SDL_Rect btn_desactiverSol_1 = {1010, 400, 170, 40};

//Creation des boutons de la solution 2
static SDL_Rect btn_activerSol_2 = {820, 490, 170, 40};
static SDL_Rect btn_desactiverSol_2 = {1010, 490, 170, 40};

//Creation des boutons de la solution 3
static SDL_Rect btn_activerSol_3 = {820, 580, 170, 40};
static SDL_Rect btn_desactiverSol_3 = {1010, 580, 170, 40};

//Creation des boutons de la solution 4
static SDL_Rect btn_correction_4 = {820, 670, 360, 40};

// Bouton unique pour activer/désactiver piétons + feux + lecteur-rédacteur
static SDL_Rect btn_toggle_pietons = {820, 744, 360, 40};

/*===================================================================================================================*/
/*                                   INITIALISATION DE LA POLICE D'ECRITURE                                          */
/*===================================================================================================================*/

int menu_init(void)
{

    //initialisation
    if (TTF_Init() != 0) {
        fprintf(stderr, "Erreur TTF_Init : %s", TTF_GetError());
        return 0;
    }

    //Ceation de la police d'ecriture
    police_titre = TTF_OpenFont("/usr/share/fonts/truetype/ubuntu/Ubuntu-B.ttf", 40);
    police_bouton  = TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf", 20);
    police_solution = TTF_OpenFont("/usr/share/fonts/truetype/ubuntu/Ubuntu-B.ttf", 24);

    if (police_titre == NULL)
    {
        fprintf(stderr, "Erreur police : %s\n", TTF_GetError());
        return 0;
    }
    return 1;
}

/*===================================================================================================================*/
/*                                           LIBERATION DE LA POLICE                                                 */
/*===================================================================================================================*/

void menu_quitter(void)
{
    if(police_titre != NULL) TTF_CloseFont(police_titre);
    if(police_bouton != NULL) TTF_CloseFont(police_bouton);
    if(police_solution != NULL) TTF_CloseFont(police_solution);
    TTF_Quit();
}

/*===================================================================================================================*/
/*                                        FONCTION DE DESSIN DE BOUTON                                               */
/*===================================================================================================================*/

static void dessiner_bouton(SDL_Renderer *renderer, SDL_Rect *r, const char *txt, SDL_Color couleur)
{

    //Effet de survol et de clic
    SDL_Point souris;
    Uint32 etat_souris = SDL_GetMouseState(&souris.x, &souris.y);

    if (SDL_PointInRect(&souris, r) && r != &zone_vitesse && r != &zone_tick)
    {
        if (etat_souris & SDL_BUTTON(SDL_BUTTON_LEFT))
        {
            //clic : plus sombre
            couleur.r = couleur.r * 70 / 100;
            couleur.g = couleur.g * 70 / 100;
            couleur.b = couleur.b * 70 / 100;
        }
        else
        {
            //survol : plus clair
            couleur.r += (255 - couleur.r) * 25 / 100;
            couleur.g += (255 - couleur.g) * 25 / 100;
            couleur.b += (255 - couleur.b) * 25 / 100;
        }
    }

    //Dessin des rectangles des bouttons
    SDL_SetRenderDrawColor(renderer, couleur.r, couleur.g, couleur.b, 255);
    SDL_RenderFillRect(renderer, r);

    SDL_Color blanc = {255, 255, 255, 255};

    //creation de la surface
    SDL_Surface *s = TTF_RenderUTF8_Blended(police_bouton, txt, blanc);

    if(s == NULL)
    {
        return;
    }

    //Creation de la texture et la surface
    SDL_Texture *t = SDL_CreateTextureFromSurface(renderer, s);
    SDL_Rect d = {(*r).x + ((*r).w - (*s).w) / 2, (*r).y + ((*r).h + (*s).h) / 2 - 20, (*s).w, (*s).h};
    SDL_RenderCopy(renderer, t, NULL, &d);
    SDL_DestroyTexture(t);
    SDL_FreeSurface(s);
}

/*===================================================================================================================*/
/*                                        FONCTION DE CLIC DU BOUTTON                                                */
/*===================================================================================================================*/

int menu_clic(int x, int y) 
{
    SDL_Point p = {x, y};

    //appel des fonctions de paramétrage de la solution
    if (SDL_PointInRect(&p, &btn_play)) return 1;
    if (SDL_PointInRect(&p, &btn_stop)) return 0;
    if (SDL_PointInRect(&p, &btn_replay)) return -2;
    if (SDL_PointInRect(&p, &btn_moins)) return 2;
    if (SDL_PointInRect(&p, &btn_plus)) return 3;
    if (SDL_PointInRect(&p, &btn_lancement)) return LANCEMENT_ALEATOIRE;

    //appel des fonctions d'appels de l'interblocage
    if (SDL_PointInRect(&p, &btn_interblocage_1)) return INTERBLOCAGE_1;
    if (SDL_PointInRect(&p, &btn_interblocage_2)) return INTERBLOCAGE_2;
    if (SDL_PointInRect(&p, &btn_interblocage_3)) return INTERBLOCAGE_3;

    //appel des fonctions d'activation et de désactivation de la solution
    if (SDL_PointInRect(&p, &btn_activerSol_1)) return ACTIVER_SOLUTION_1;
    if (SDL_PointInRect(&p, &btn_desactiverSol_1)) return DESACTIVER_SOLUTION_1;
    if (SDL_PointInRect(&p, &btn_activerSol_2)) return ACTIVER_SOLUTION_2;
    if (SDL_PointInRect(&p, &btn_desactiverSol_2)) return DESACTIVER_SOLUTION_2;
    if (SDL_PointInRect(&p, &btn_activerSol_3)) return ACTIVER_SOLUTION_3;
    if (SDL_PointInRect(&p, &btn_desactiverSol_3)) return DESACTIVER_SOLUTION_3;
    if (SDL_PointInRect(&p, &btn_correction_4)) return DECLENCHER_CORRECTION;
    if (SDL_PointInRect(&p, &btn_toggle_pietons)) return TOGGLE_PIETONS;
    return -1;
}

/*===================================================================================================================*/
/*                                    FONCTION DE DETECTION DE L'INTERBLOCAGE                                        */
/*===================================================================================================================*/
void detection_interblocage(int interblocage_detecte)
{
    if (interblocage_detecte)
    {
        snprintf(interblocage, sizeof(interblocage), "INTERBLOCAGE");
    }
    else
    {
        snprintf(interblocage, sizeof(interblocage), "CIRCULATION NORMAL");
    }
}

/*===================================================================================================================*/
/*                                        AFFICHAGE DU MENU D'ECHANGE                                                */
/*===================================================================================================================*/


void menu_afficher(SDL_Renderer *renderer, int vitesse, int interblocage_detecte, int tick)
{

    //panneau de configuration
    SDL_Rect panneau = { MENU_X, 0, MENU_L, MENU_H };
    SDL_SetRenderDrawColor(renderer, 30, 41, 59, 255);
    SDL_RenderFillRect(renderer, &panneau);

    //creation de la couleur blanc
    SDL_Color blanc = {255, 255, 255, 255};

    //affichage du titre
    SDL_Surface *surf = TTF_RenderUTF8_Blended(police_titre, "SIMULATION", blanc);
    if (surf == NULL) return;

    //affichage du titre l'interblocage
    SDL_Surface *surf2 = TTF_RenderUTF8_Blended(police_solution, "INTERBLOCAGE", blanc);
    if (surf2 == NULL) return;

    //affichage du titre STATEGIE 1
    SDL_Surface *surf3 = TTF_RenderUTF8_Blended(police_solution, "SOLUTION 1 : SEMAPHORE", blanc);
    if (surf3 == NULL) return;

    //affichage du titre STATEGIE 2
    SDL_Surface *surf4 = TTF_RenderUTF8_Blended(police_solution, "SOLUTION 2 : HOLD AND WAIT", blanc);
    if (surf4 == NULL) return;

    //affichage du titre STATEGIE 2
    SDL_Surface *surf8 = TTF_RenderUTF8_Blended(police_solution, "SOLUTION 3 : BANQUIER ADAPTE", blanc);
    if (surf8 == NULL) return;

    //affichage du titre STATEGIE 4
    SDL_Surface *surf7 = TTF_RenderUTF8_Blended(police_solution, "SOLUTION 4 : CORRECTION", blanc);
    if (surf7 == NULL) return;

    //affichage du titre de la partie piétons / feux
    SDL_Surface *surf9 = TTF_RenderUTF8_Blended(police_solution, "SOLUTION 5 : PIETONS / FEUX", blanc);
    if (surf9 == NULL) return;

    //Creation de la texture d'affichage pour le titre
    SDL_Texture *tex = SDL_CreateTextureFromSurface(renderer, surf);
    SDL_Rect dest = { MENU_X + (MENU_L - (*surf).w) / 2, 12, (*surf).w, (*surf).h };
    SDL_RenderCopy(renderer, tex, NULL, &dest);

    //Creation de la texture d'affichage de la statégie 1
    SDL_Texture *tex3 = SDL_CreateTextureFromSurface(renderer, surf3);
    SDL_Rect dest3 = { MENU_X + (MENU_L - (*surf3).w) / 2, 366, (*surf3).w, (*surf3).h };
    SDL_RenderCopy(renderer, tex3, NULL, &dest3);

    //Creation de la texture d'affichage de la statégie 2
    SDL_Texture *tex4 = SDL_CreateTextureFromSurface(renderer, surf4);
    SDL_Rect dest4 = { MENU_X + (MENU_L - (*surf4).w) / 2, 456, (*surf4).w, (*surf4).h };
    SDL_RenderCopy(renderer, tex4, NULL, &dest4);

    //Creation de la texture d'affichage de la statégie 3
    SDL_Texture *tex8 = SDL_CreateTextureFromSurface(renderer, surf8);
    SDL_Rect dest8 = { MENU_X + (MENU_L - (*surf8).w) / 2, 546, (*surf8).w, (*surf8).h };
    SDL_RenderCopy(renderer, tex8, NULL, &dest8);

    //Creation de la texture d'affichage de la statégie 4
    SDL_Texture *tex7 = SDL_CreateTextureFromSurface(renderer, surf7);
    SDL_Rect dest7 = { MENU_X + (MENU_L - (*surf7).w) / 2, 636, (*surf7).w, (*surf7).h };
    SDL_RenderCopy(renderer, tex7, NULL, &dest7);

    //Creation de la texture d'affichage du titre piétons / feux
    SDL_Texture *tex9 = SDL_CreateTextureFromSurface(renderer, surf9);
    SDL_Rect dest9 = { MENU_X + (MENU_L - (*surf9).w) / 2, 712, (*surf9).w, (*surf9).h };
    SDL_RenderCopy(renderer, tex9, NULL, &dest9);

    //Creation de la texture d'affichage pour l'interblocage
    SDL_Texture *tex2 = SDL_CreateTextureFromSurface(renderer, surf2);
    SDL_Rect dest2 = { MENU_X + (MENU_L - (*surf2).w) / 2, 274, (*surf2).w, (*surf2).h };
    SDL_RenderCopy(renderer, tex2, NULL, &dest2);

    //LIberation des textures
    SDL_DestroyTexture(tex);
    SDL_FreeSurface(surf);
    SDL_DestroyTexture(tex2);
    SDL_FreeSurface(surf2);
    SDL_DestroyTexture(tex3);
    SDL_FreeSurface(surf3);
    SDL_DestroyTexture(tex4);
    SDL_FreeSurface(surf4);
    SDL_DestroyTexture(tex8);
    SDL_FreeSurface(surf8);
    SDL_DestroyTexture(tex7);
    SDL_FreeSurface(surf7);
    SDL_DestroyTexture(tex9);
    SDL_FreeSurface(surf9);

    //Creation des bouttons play et stop
    SDL_Color vert = {39, 174, 96, 255};
    SDL_Color rouge = {192, 57, 43, 255};
    SDL_Color jaune = {255, 193, 7, 255};
    dessiner_bouton(renderer, &btn_lancement, "LANCEMENT ALEATOIRE", vert);
    dessiner_bouton(renderer, &btn_play, "PLAY", vert);
    dessiner_bouton(renderer, &btn_stop, "STOP", rouge);
    dessiner_bouton(renderer, &btn_replay, "REPLAY", jaune);

    //creation des boutton de vitesse
    SDL_Color gris = {52, 73, 94, 255};
    SDL_Color bleu = {41, 128, 185, 255};
    char texte[32];
    snprintf(texte, sizeof(texte), "Vitesse : %d", vitesse);
    dessiner_bouton(renderer, &btn_moins, "-", bleu);
    dessiner_bouton(renderer, &zone_vitesse, texte, gris);
    dessiner_bouton(renderer, &btn_plus, "+", bleu);

    //creation du compteur de ticks
    char texte_tick[32];
    snprintf(texte_tick, sizeof(texte_tick), "TICKS : %05d", tick);
    dessiner_bouton(renderer, &zone_tick, texte_tick, gris);

    //creation du boutton d'interblocage
    dessiner_bouton(renderer, &btn_interblocage_1, "INTER 1", vert);
    dessiner_bouton(renderer, &btn_interblocage_2, "INTER 2", rouge);
    dessiner_bouton(renderer, &btn_interblocage_3, "INTER 3", jaune);

    //creation du boutton d'activation et de désactivation de la solution 1
    dessiner_bouton(renderer, &btn_activerSol_1, "ACTIVER", rouge);
    dessiner_bouton(renderer, &btn_desactiverSol_1, "DESACTIVER", jaune);

    //creation du boutton d'activation et de désactivation de la solution 2
    dessiner_bouton(renderer, &btn_activerSol_2, "ACTIVER", rouge);
    dessiner_bouton(renderer, &btn_desactiverSol_2, "DESACTIVER", jaune);

    //creation du boutton d'activation et de désactivation de la solution 2
    dessiner_bouton(renderer, &btn_activerSol_3, "ACTIVER", rouge);
    dessiner_bouton(renderer, &btn_desactiverSol_3, "DESACTIVER", jaune);

    //creation du boutton d'activation et de désactivation de la solution 4
    dessiner_bouton(renderer, &btn_correction_4, "CORRIGER", rouge);

    //bouton unique : active ou désactive piétons + feux + verrou
    if (pietons_est_actif())
        dessiner_bouton(renderer, &btn_toggle_pietons, "DESACTIVER PIETONS", rouge);
    else
        dessiner_bouton(renderer, &btn_toggle_pietons, "ACTIVER PIETONS", vert);

    //affichage des messages de prevention
    char prevention[32];
    if(!anneau_est_actif() && !anneau_est_actif2() && !banquier_est_actif())
    {
        snprintf(prevention, sizeof(prevention), "SOLUTION DESACTIVER");
    }
    else if(banquier_est_actif())
    {
        snprintf(prevention, sizeof(prevention), "SOLUTION 3 ACTIVER");
    }
    else if(anneau_est_actif2())
    {
        snprintf(prevention, sizeof(prevention), "SOLUTION 2 ACTIVER");
    }
    else
    {
        snprintf(prevention, sizeof(prevention), "SOLUTION 1 ACTIVER");
    }
    
    SDL_Surface *pop = TTF_RenderUTF8_Blended(police_solution, prevention, jaune);
    if (pop == NULL) return;

    //Creation de la texture d'affichage pour le titre
    SDL_Texture *tex5 = SDL_CreateTextureFromSurface(renderer, pop);
    SDL_Rect dest5 = { 5 , 20, (*pop).w, (*pop).h };
    SDL_RenderCopy(renderer, tex5, NULL, &dest5);

    //Liberation des textures
    SDL_DestroyTexture(tex5);
    SDL_FreeSurface(pop);

    //affichage du message de détection d'interblocage
    detection_interblocage(interblocage_detecte);
    SDL_Color couleur_inter = interblocage_detecte ? rouge : vert;
    SDL_Surface *pop2 = TTF_RenderUTF8_Blended(police_solution, interblocage, couleur_inter);
    if (pop2 == NULL) return;

    //Creation de la texture d'affichage pour le titre
    SDL_Texture *tex6 = SDL_CreateTextureFromSurface(renderer, pop2);
    SDL_Rect dest6 = {MENU_H / 2 + 100 , 20, (*pop2).w, (*pop2).h };
    SDL_RenderCopy(renderer, tex6, NULL, &dest6);

    //Liberation des textures
    SDL_DestroyTexture(tex6);
    SDL_FreeSurface(pop2);
}
