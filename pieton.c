/*
    pieton.c
    Module de gestion des piétons, des feux de signalisation (cycle de 5 ticks)
    et du verrou lecteur-rédacteur protégeant chaque passage piéton.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include "pieton.h"
#include "interface.h"

//structure representant le verrou lecteur-redacteur d'un passage pieton
typedef struct {
    int nb_lecteurs;
    int nb_redacteurs;
} VerrouPassage;

//structure decrivant un pieton et sa progression sur un passage
typedef struct 
{
    int actif;
    int passage;
    int sens;
    int etape;
    int lecteur;
    int en_attente;
} Pieton;

//tableaux des verrous et des pietons, et variables d'etat globales
static VerrouPassage verrous[NB_PASSAGES];
static Pieton pietons[MAX_PIETONS];
static int actif = 0;
static int feu_voitures_vert = 1;

//texture SDL du sprite pieton et taille d'affichage en pixels
static SDL_Texture *texture_pieton = NULL;
#define TAILLE_PIETON 36

/*===================================================================================================================*/
/*                                      FONCTION DE VERIFICATION D'ACTIVATION                                        */
/*===================================================================================================================*/

int pietons_est_actif(void)
{
    return actif;
}

/*===================================================================================================================*/
/*                                    FONCTION D'ACTIVATION DES PIETONS / FEUX                                       */
/*===================================================================================================================*/

void pietons_activer(void)
{
    if (actif) return;

    //remet a zero les pietons, les verrous et demarre au feu vert voitures
    memset(pietons, 0, sizeof(pietons));
    memset(verrous, 0, sizeof(verrous));
    feu_voitures_vert = 1;
    actif = 1;
}

/*===================================================================================================================*/
/*                                  FONCTION DE DESACTIVATION DES PIETONS / FEUX                                     */
/*===================================================================================================================*/

void pietons_desactiver(void)
{
    //desactive le module et reinitialise les tableaux internes
    actif = 0;
    feu_voitures_vert = 1;
    memset(pietons, 0, sizeof(pietons));
    memset(verrous, 0, sizeof(verrous));
}

/*===================================================================================================================*/
/*                                FONCTION DE REINITIALISATION DES PIETONS / FEUX                                    */
/*===================================================================================================================*/

void pietons_reinitialiser(void)
{
    //remet completement le module a son etat initial (REPLAY / fermeture)
    actif = 0;
    feu_voitures_vert = 1;
    memset(pietons, 0, sizeof(pietons));
    memset(verrous, 0, sizeof(verrous));
}

/*===================================================================================================================*/
/*                                     FONCTION DE MISE A JOUR DES FEUX                                              */
/*===================================================================================================================*/

// Change la couleur des feux toutes les 5 ticks : 1 = vert voitures, 0 = rouge voitures (pietons)
void pietons_maj_feux(int tick)
{
    if (!actif) return;
    feu_voitures_vert = ((tick / 5) % 2 == 0);
}

/*===================================================================================================================*/
/*                               FONCTION DE CORRESPONDANCE CASE -> PASSAGE                                          */
/*===================================================================================================================*/

int passage_de_case(int colonne, int ligne)
{
    //associe les coordonnees des 4 passages cloutes a leur identifiant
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

/*===================================================================================================================*/
/*                                FONCTION D'ENTREE EN LECTURE (PIETON)                                              */
/*===================================================================================================================*/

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

/*===================================================================================================================*/
/*                               FONCTION DE SORTIE DE LECTURE (PIETON)                                              */
/*===================================================================================================================*/

void rw_sortir_lecture(int passage)
{
    if (passage < 0 || passage >= NB_PASSAGES)
        return;
    
    //decremente le compteur de pietons presents sur le passage
    if (verrous[passage].nb_lecteurs > 0)
        verrous[passage].nb_lecteurs--;
}

/*===================================================================================================================*/
/*                               FONCTION D'ENTREE EN ECRITURE (VOITURE)                                             */
/*===================================================================================================================*/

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

/*===================================================================================================================*/
/*                              FONCTION DE SORTIE D'ECRITURE (VOITURE)                                              */
/*===================================================================================================================*/

void rw_sortir_ecriture(int passage)
{
    if (passage < 0 || passage >= NB_PASSAGES)
        return;
    
    //decremente le compteur de voitures presentes sur le passage
    if (verrous[passage].nb_redacteurs > 0)
        verrous[passage].nb_redacteurs--;
}

/*===================================================================================================================*/
/*                               FONCTION DE LECTURE DU NOMBRE DE PIETONS                                            */
/*===================================================================================================================*/

int rw_nb_lecteurs(int passage)
{
    if (passage < 0 || passage >= NB_PASSAGES)
        return 0;

    return verrous[passage].nb_lecteurs;
}

/*===================================================================================================================*/
/*                                 FONCTION D'AJOUT ALEATOIRE D'UN PIETON                                            */
/*===================================================================================================================*/

void pietons_ajouter_aleatoire(void)
{
    if (!actif) return;

    //recherche un emplacement libre dans le tableau des pietons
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

    //initialise le nouveau pieton sur un passage et un sens aleatoires
    Pieton *p = &pietons[idx];
    (*p).actif = 1;
    (*p).passage = rand() % NB_PASSAGES;
    (*p).sens = rand() % 2;
    (*p).etape = 0;
    (*p).lecteur = 0;
    (*p).en_attente = 0;
}

/*===================================================================================================================*/
/*                                   FONCTION D'AVANCEMENT DES PIETONS                                               */
/*===================================================================================================================*/

void pietons_avancer(void)
{
    if (!actif) return;

    //fait progresser chaque pieton actif d'une etape a chaque tick
    for (int i = 0; i < MAX_PIETONS; i++)
    {
        Pieton *p = &pietons[i];
        if (!(*p).actif) continue;

        switch ((*p).etape)
        {
        //etape 0 : attend au bord du passage jusqu'a obtenir le verrou lecture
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

        //etape 1 : avance sur la deuxieme voie du passage
        case 1:
            (*p).etape = 2;
            break;
        
        //etape 2 : quitte la route et libere le verrou lecture
        case 2:
            (*p).etape = 3;
            if ((*p).lecteur)
            {
                rw_sortir_lecture((*p).passage);
                (*p).lecteur = 0;
            }
            break;
            
        //fin de traversee : desactive le pieton
        default:
            (*p).actif = 0;
            break;
        }
    }

}

/*===================================================================================================================*/
/*                               FONCTION DE CHARGEMENT DE LA TEXTURE PIETON                                         */
/*===================================================================================================================*/

int charger_texture_pieton(SDL_Renderer *renderer)
{
    //charge l'image PNG du pieton
    texture_pieton = IMG_LoadTexture(renderer, "pietons/pieton.png");

    if (texture_pieton == NULL)
    {
        fprintf(stderr, "Erreur chargement pietons/pieton.png : %s\n", IMG_GetError());
        return 0;
    }
    return 1;

}

/*===================================================================================================================*/
/*                               FONCTION DE LIBERATION DE LA TEXTURE PIETON                                         */
/*===================================================================================================================*/

void liberer_texture_pieton(void)
{
    //libere la texture SDL si elle a ete chargee
    if (texture_pieton != NULL)
    {
        SDL_DestroyTexture(texture_pieton);
        texture_pieton = NULL;
    }
}

/*===================================================================================================================*/
/*                               FONCTION DE CALCUL DE POSITION D'UN PIETON                                          */
/*===================================================================================================================*/

static void position_pieton(const Pieton *p, int *x, int *y)
{
    int cx, cy;

    //determine la cellule en fonction du passage, de l'etape et du sens de traversee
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

    //convertit les coordonnees de cellule en pixels (centre de la case)
    *x = cx * CELL_SIZE + CELL_SIZE / 2;
    *y = cy * CELL_SIZE + CELL_SIZE / 2;
}

/*===================================================================================================================*/
/*                                   FONCTION D'AFFICHAGE DES PIETONS                                                */
/*===================================================================================================================*/

void afficher_pietons(SDL_Renderer *renderer)
{
    if (!actif || texture_pieton == NULL)
        return;
    
    //dessine chaque pieton actif centre sur sa position calculee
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

/*===================================================================================================================*/
/*                        FONCTION D'AUTORISATION D'ENTREE D'UN VEHICULE SUR UN PASSAGE                              */
/*===================================================================================================================*/

int pieton_autoriser_entree_vehicule(Vehicule *v, int colonne, int ligne)
{
    if(!actif)
        return 1;

    int passage = passage_de_case(colonne, ligne);

    //autorise si la cible n'est pas un passage ou si le vehicule y est deja reserve
    if (passage < 0 || (*v).passage_reserve == passage)
        return 1;
    
    //tente d'acquerir le verrou ecriture du nouveau passage
    if (!rw_entrer_ecriture(passage))
        return 0;
    
    //libere l'eventuel ancien passage reserve
    if ((*v).passage_reserve >= 0)
        rw_sortir_ecriture((*v).passage_reserve);

    (*v).passage_reserve = passage;
    return 1;
}

/*===================================================================================================================*/
/*                       FONCTION DE MISE A JOUR DE LA RESERVATION D'UN PASSAGE                                      */
/*===================================================================================================================*/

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

/*===================================================================================================================*/
/*                        FONCTION DE LIBERATION DE LA RESERVATION D'UN PASSAGE                                      */
/*===================================================================================================================*/

void pieton_liberer_reservation_vehicule(Vehicule *v)
{
    if ((*v).passage_reserve < 0)
        return;

    //libere le verrou du passage detenu par le vehicule (sortie de grille)
    rw_sortir_ecriture((*v).passage_reserve);
    (*v).passage_reserve = -1;
}

/*===================================================================================================================*/
/*                              FONCTION D'AFFICHAGE DES FEUX DE SIGNALISATION                                       */
/*===================================================================================================================*/

void afficher_feux(SDL_Renderer *renderer)
{
    if (!actif)
        return;
    
    //coordonnees en pixels des quatre boitiers de feux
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

    //dessine chaque boitier de feu et sa couleur selon feu_voitures_vert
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