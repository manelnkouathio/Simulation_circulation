/*
    pieton.c
    Module de base pour les piétons, les feux et le verrou lecteur-rédacteur.
    Pour l'instant, on gère uniquement l'état et la syncrhonisation.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include "pieton.h"
#include "interface.h"

typedef struct {
    int nb_lecteurs;
    int nb_redacteurs;
} VerrouPassage;

typedef struct 
{
    int actif;
    int passage;
    int sens;
    int etape;
    int lecteur;
    int en_attente;
} Pieton;


static VerrouPassage verrous[NB_PASSAGES];
static Pieton pietons[MAX_PIETONS];
static int actif = 0;
static int feu_voitures_vert = 1;

static SDL_Texture *texture_pieton = NULL;
#define TAILLE_PIETON 36

int pietons_est_actif(void)
{
    return actif;
}

void pietons_activer(void)
{
    if (actif) return;

    memset(pietons, 0, sizeof(pietons));
    memset(verrous, 0, sizeof(verrous));
    feu_voitures_vert = 1;
    actif = 1;
}

void pietons_desactiver(void)
{
    actif = 0;
    feu_voitures_vert = 1;
    memset(pietons, 0, sizeof(pietons));
    memset(verrous, 0, sizeof(verrous));
}

void pietons_reinitialiser(void)
{
    actif = 0;
    feu_voitures_vert = 1;
    memset(pietons, 0, sizeof(pietons));
    memset(verrous, 0, sizeof(verrous));
}

// Change la couleur des feux toutes les 5 ticks : 1 = vert voitures, 0 = rouge voitures (pietons)
void pietons_maj_feux(int tick)
{
    if (!actif) return;
    feu_voitures_vert = ((tick / 5) % 2 == 0);
}


int passage_de_case(int colonne, int ligne)
{
    if (ligne == 2 && (colonne == 4 || colonne == 5))
        return PASSAGE_NORD;
    
    if (ligne == 7 && (colonne == 4 || colonne == 5))
        return PASSAGE_SUD;

    if (colonne == 2 && (ligne == 4 || ligne == 5))
        return PASSAGE_OUEST;

    if (colonne == 7 && (ligne == 4 || ligne == 5))
        return PASSAGE_EST;

    return -1;
}

int rw_entrer_lecture(int passage)
{
    if (passage < 0 || passage >= NB_PASSAGES)
        return 0;
    
    if (!actif)
        return 1;
    
    // Les pietons ne traversent que lorsque le feu est rouge pour les voitures
    // et qu'aucune voiture n'est encore sur le passage
    if (feu_voitures_vert || verrous[passage].nb_redacteurs > 0)
        return 0;

    verrous[passage].nb_lecteurs++;
    return 1;
}

void rw_sortir_lecture(int passage)
{
    if (passage < 0 || passage >= NB_PASSAGES)
        return;
    
    if (verrous[passage].nb_lecteurs > 0)
        verrous[passage].nb_lecteurs--;
}

int rw_entrer_ecriture(int passage)
{
    if (passage < 0 || passage >= NB_PASSAGES)
        return 0;
    
    if (!actif)
        return 1;
    
    // Les voitures entrent uniquement au feu vert et lorsqu'aucun pieton n'est sur le passage
    // Plusieurs voitures peuvent occuper les 2 voies du meme passage en meme temps
    if (!feu_voitures_vert || verrous[passage].nb_lecteurs > 0)
    {
        return 0;
    }

    verrous[passage].nb_redacteurs++;
    return 1;
}

void rw_sortir_ecriture(int passage)
{
    if (passage < 0 || passage >= NB_PASSAGES)
        return;
    
    if (verrous[passage].nb_redacteurs > 0)
        verrous[passage].nb_redacteurs--;
}

int rw_nb_lecteurs(int passage)
{
    if (passage < 0 || passage >= NB_PASSAGES)
        return 0;

    return verrous[passage].nb_lecteurs;
}

void pietons_ajouter_aleatoire(void)
{
    if (!actif) return;

    int idx = -1;
    for (int i = 0; i < MAX_PIETONS; i++)
    {
        if (!pietons[i].actif)
        {
            idx = i;
            break;
        }
    }

    if (idx < 0) return;

    Pieton *p = &pietons[idx];
    (*p).actif = 1;
    (*p).passage = rand() % NB_PASSAGES;
    (*p).sens = rand() % 2;
    (*p).etape = 0;
    (*p).lecteur = 0;
    (*p).en_attente = 0;
}

void pietons_avancer(void)
{
    if (!actif) return;

    for (int i = 0; i < MAX_PIETONS; i++)
    {
        Pieton *p = &pietons[i];
        if (!(*p).actif) continue;

        switch ((*p).etape)
        {
        case 0 :
            if(rw_entrer_lecture((*p).passage))
            {
                (*p).en_attente = 0;
                (*p).lecteur = 1;
                (*p).etape = 1;
            }
            else
            {
                (*p).en_attente = 1;
            }
            break;

        case 1:
            (*p).etape = 2;
            break;
        
        case 2:
            (*p).etape = 3;
            if ((*p).lecteur)
            {
                rw_sortir_lecture((*p).passage);
                (*p).lecteur = 0;
            }
            break;
            
        
        default:
            (*p).actif = 0;
            break;
        }
    }

}

int charger_texture_pieton(SDL_Renderer *renderer)
{
    texture_pieton = IMG_LoadTexture(renderer, "pietons/pieton.png");

    if (texture_pieton == NULL)
    {
        fprintf(stderr, "Erreur chargement pietons/pieton.png : %s\n", IMG_GetError());
        return 0;
    }
    return 1;

}

void liberer_texture_pieton(void)
{
    if (texture_pieton != NULL)
    {
        SDL_DestroyTexture(texture_pieton);
        texture_pieton = NULL;
    }
}

static void position_pieton(const Pieton *p, int *x, int *y)
{
    int cx, cy;

    switch ((*p).passage)
    {
        case PASSAGE_NORD:
            cx = 3 + (*p).etape;
            cy = 2;
            if ((*p).sens) cx = 6 - (*p).etape;
            break;

        case PASSAGE_SUD:
            cx = 3 + (*p).etape;
            cy = 7;
            if ((*p).sens) cx = 6 - (*p).etape;
            break;

        case PASSAGE_OUEST:
            cx = 2;
            cy = 3 + (*p).etape;
            if ((*p).sens) cy = 6 - (*p).etape;
            break;

        default: // PASSAGE_EST
            cx = 7;
            cy = 3 + (*p).etape;
            if ((*p).sens) cy = 6 - (*p).etape;
            break;
    }

    *x = cx * CELL_SIZE + CELL_SIZE / 2;
    *y = cy * CELL_SIZE + CELL_SIZE / 2;
}

void afficher_pietons(SDL_Renderer *renderer)
{
    if (!actif || texture_pieton == NULL)
        return;
    
    for (int i = 0; i < MAX_PIETONS; i++)
    {
        if(!pietons[i].actif)
            continue;

        int x, y;
        position_pieton(&pietons[i], &x, &y);

        SDL_Rect dest = {x - TAILLE_PIETON / 2, y - TAILLE_PIETON / 2, TAILLE_PIETON, TAILLE_PIETON};

        SDL_RenderCopy(renderer, texture_pieton, NULL, &dest);
    }
}

int pieton_autoriser_entree_vehicule(Vehicule *v, int colonne, int ligne)
{
    if(!actif)
        return 1;

    int passage = passage_de_case(colonne, ligne);

    if (passage < 0 || (*v).passage_reserve == passage)
        return 1;
    
    if (!rw_entrer_ecriture(passage))
        return 0;
    
    if ((*v).passage_reserve >= 0)
        rw_sortir_ecriture((*v).passage_reserve);

    (*v).passage_reserve = passage;
    return 1;
}

void pieton_maj_reservation_vehicule(Vehicule *v)
{
    if ((*v).passage_reserve < 0)
        return;

    int passage = passage_de_case((*v).colonne, (*v).ligne);

    // Le véhicule a quitté le passage : on libère le verrou
    if (passage != (*v).passage_reserve)
    {
        rw_sortir_ecriture((*v).passage_reserve);
        (*v).passage_reserve = -1;
    }
}

void pieton_liberer_reservation_vehicule(Vehicule *v)
{
    if ((*v).passage_reserve < 0)
        return;

    rw_sortir_ecriture((*v).passage_reserve);
    (*v).passage_reserve = -1;
}

void afficher_feux(SDL_Renderer *renderer)
{
    if (!actif)
        return;
    
    const int fx[NB_PASSAGES] = {
        3 * CELL_SIZE + 22,   
        6 * CELL_SIZE + 22,   
        2 * CELL_SIZE + 22,   
        7 * CELL_SIZE + 22 
    };

    const int fy[NB_PASSAGES] = {
        2 * CELL_SIZE + 18,  
        7 * CELL_SIZE + 18,   
        3 * CELL_SIZE + 30,   
        6 * CELL_SIZE + 20  
    };

    for (int p = 0; p < NB_PASSAGES; p++)
    {
        SDL_Rect boite = { fx[p], fy[p], 18, 38};
    
        SDL_SetRenderDrawColor(renderer, 25, 25, 25, 255);
        SDL_RenderFillRect(renderer, &boite);

        SDL_SetRenderDrawColor(renderer, 90, 90, 90, 255);
        SDL_RenderDrawRect(renderer, &boite);
        
        if (feu_voitures_vert)
            SDL_SetRenderDrawColor(renderer, 46, 204, 113, 255);  // vert voitures
        else
            SDL_SetRenderDrawColor(renderer, 231, 76, 60, 255);   // rouge voitures (pietons)

        fill_circle(renderer, fx[p] + 9, fy[p] + 19, 6);
    }
}