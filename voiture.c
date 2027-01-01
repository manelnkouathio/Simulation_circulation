/*
    voiture.c
    Ce code gere le chargement et la liberation des textures des vehicules,
    leur creation avec leurs besoins en quadrants, leurs deplacements, le recul
    via l'historique et leur affichage a l'ecran avec SDL2.
*/

#include <stdio.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include "pieton.h"
#include "voiture.h"

/*===================================================================================================================*/
/*                                            CHARGEMENT DE LA TEXTURES                                              */
/*===================================================================================================================*/

//tableau des textures chargees par type de vehicule et par direction
static SDL_Texture *textures[NB_TYPES][4];

//noms des fichiers images associes a chaque type de vehicule
static const char *nom[NB_TYPES] = {
    "voiture_01", "voiture_02", "voiture_03", "voiture_04",
    "voiture_05", "voiture_06", "voiture_07", "voiture_08",
    "voiture_09", "voiture_10", "voiture_11", "voiture_12",
    "voiture_13", "voiture_14", "voiture_15", "voiture_16"
};

//suffixes des fichiers images correspondant aux quatre directions
static const char *direction_suffixe[4] = {"haut", "droite", "bas", "gauche"};

/*===================================================================================================================*/
/*                                    FONCTION DE CHARGEMENT DE TEXTURE                                              */
/*===================================================================================================================*/

int charger_textures(SDL_Renderer *renderer)
{
    
    char voiture[128];

    //Boucle de chargement de la textures
    for(int t = 0; t < NB_TYPES; t++){
        for(int d = 0; d < 4; d++){

            //Création du nom de chaque voiture
            snprintf(voiture, sizeof(voiture), "véhicule/%s_%s.png", nom[t], direction_suffixe[d]);

            //chargement des textures de chaque voitures
            textures[t][d] = IMG_LoadTexture(renderer, voiture);

            if(textures[t][d] == NULL)
            {
                fprintf(stderr, "Erreur chargement %s : %s", voiture, IMG_GetError());
                return 0;
            }

        }
    }
    return 1;
}

/*===================================================================================================================*/
/*                                    FONCTION DE LIBERATION DE TEXTURES                                             */
/*===================================================================================================================*/

void liberer_textures(void)
{
    //detruit chaque texture SDL chargee en memoire
    for(int t = 0; t < NB_TYPES; t++){
        for(int d = 0; d < 4; d++){
            if(textures[t][d] != NULL){
                SDL_DestroyTexture(textures[t][d]);
            }
        }
    }
}

/*===================================================================================================================*/
/*                                    FONCTION DE CREATION DE LA VOITURE                                             */
/*===================================================================================================================*/

Vehicule voiture_creer(TypeVehicule type, Direction dir, int colonne, int ligne)
{
    Vehicule v;
    v.actif = 1;
    v.type = type;
    v.direction = dir;
    v.colonne = colonne;
    v.ligne = ligne;
    v.etat = ROULE;
    v.passage_reserve = -1;
    v.jeton = 0;
    v.nb_pas = 0;
 
    //initialisation des besoins en quadrants (need) selon le type de vehicule
    switch (type)
    {
        case VOITURE_01:
            v.need[0] = 0;
            v.need[1] = 0;
            v.need[2] = 1;
            v.need[3] = 0;
            break;
        case VOITURE_02:
            v.need[0] = 0;
            v.need[1] = 1;
            v.need[2] = 1;
            v.need[3] = 0;
            break;
        case VOITURE_03:
            v.need[0] = 1;
            v.need[1] = 1;
            v.need[2] = 1;
            v.need[3] = 0;
            break;
        case VOITURE_04:
            v.need[0] = 1;
            v.need[1] = 1;
            v.need[2] = 1;
            v.need[3] = 1;
            break;
        case VOITURE_05:
            v.need[0] = 0;
            v.need[1] = 0;
            v.need[2] = 0;
            v.need[3] = 1;
            break;
        case VOITURE_06:
            v.need[0] = 0;
            v.need[1] = 0;
            v.need[2] = 1;
            v.need[3] = 1;
            break;
        case VOITURE_07:
            v.need[0] = 0;
            v.need[1] = 1;
            v.need[2] = 1;
            v.need[3] = 1;
            break;
        case VOITURE_08:
            v.need[0] = 1;
            v.need[1] = 1;
            v.need[2] = 1;
            v.need[3] = 1;
            break;
        case VOITURE_09:
            v.need[0] = 1;
            v.need[1] = 0;
            v.need[2] = 0;
            v.need[3] = 0;
            break;
        case VOITURE_10:
            v.need[0] = 1;
            v.need[1] = 0;
            v.need[2] = 0;
            v.need[3] = 1;
            break;
        case VOITURE_11:
            v.need[0] = 1;
            v.need[1] = 0;
            v.need[2] = 1;
            v.need[3] = 1;
            break;
        case VOITURE_12:
            v.need[0] = 1;
            v.need[1] = 1;
            v.need[2] = 1;
            v.need[3] = 1;
            break;
        case VOITURE_13:
            v.need[0] = 0;
            v.need[1] = 1;
            v.need[2] = 0;
            v.need[3] = 0;
            break;
        case VOITURE_14:
            v.need[0] = 1;
            v.need[1] = 1;
            v.need[2] = 0;
            v.need[3] = 0;
            break;
        case VOITURE_15:
            v.need[0] = 1;
            v.need[1] = 1;
            v.need[2] = 0;
            v.need[3] = 1;
            break;
        case VOITURE_16:
            v.need[0] = 1;
            v.need[1] = 1;
            v.need[2] = 1;
            v.need[3] = 1;
            break;
        
    }
       return v;
}

/*===================================================================================================================*/
/*                                 FONCTION DE DEPLACEMENT DE LA VOITURE                                             */
/*===================================================================================================================*/

void deplacer_voiture(Vehicule *v)
{

    //sauvegarde de la position et de la direction actuelles dans l'historique pour le recul
    if ((*v).nb_pas < MAX_PAS)
    {
        (*v).histo[(*v).nb_pas].ligne = (*v).ligne;
        (*v).histo[(*v).nb_pas].colonne = (*v).colonne;
        (*v).histo[(*v).nb_pas].direction = (*v).direction;
        (*v).nb_pas++;
    }

    switch ((*v).type)
    {
    /*=============================== ENTREE SUD ===============================*/
    case VOITURE_01:    // à droite : vers l'est
        
  
        if((*v).ligne > 5){
            (*v).direction = HAUT;
            (*v).ligne = (*v).ligne - 1;
        }
        else{
            (*v).direction = DROITE;
            (*v).colonne = (*v).colonne + 1;
        }
        break;

    case VOITURE_02:    // tout droit : vers le nord
        (*v).direction = HAUT;
        (*v).ligne = (*v).ligne - 1;
        break;

    case VOITURE_03:    // à gauche : vers l'ouest
        if((*v).ligne > 4){
            (*v).direction = HAUT;
            (*v).ligne = (*v).ligne - 1;
        }
        else{
            (*v).direction = GAUCHE;
            (*v).colonne = (*v).colonne - 1;
        }
        break;

    case VOITURE_04:    // demi-tour : vers le sud
        if((*v).colonne == 5 && (*v).ligne > 4){
            (*v).direction = HAUT;
            (*v).ligne = (*v).ligne - 1;
        }
        else if((*v).colonne == 5){
            (*v).direction = GAUCHE;
            (*v).colonne = (*v).colonne - 1;
        }
        else{
            (*v).direction = BAS;
            (*v).ligne = (*v).ligne + 1;
        }
        break;

    /*=============================== ENTREE OUEST =============================*/
    case VOITURE_05:    // à droite : vers le sud
        if((*v).colonne < 4){
            (*v).direction = DROITE;
            (*v).colonne = (*v).colonne + 1;
        }
        else{
            (*v).direction = BAS;
            (*v).ligne = (*v).ligne + 1;
        }
        break;

    case VOITURE_06:    // tout droit : vers l'est
        (*v).direction = DROITE;
        (*v).colonne = (*v).colonne + 1;
        break;

    case VOITURE_07:    // à gauche : vers le nord
        if((*v).colonne < 5){
            (*v).direction = DROITE;
            (*v).colonne = (*v).colonne + 1;
        }
        else{
            (*v).direction = HAUT;
            (*v).ligne = (*v).ligne - 1;
        }
        break;

    case VOITURE_08:    // demi-tour : vers l'ouest
        if((*v).ligne == 5 && (*v).colonne < 5){
            (*v).direction = DROITE;
            (*v).colonne = (*v).colonne + 1;
        }
        else if((*v).ligne == 5){
            (*v).direction = HAUT;
            (*v).ligne = (*v).ligne - 1;
        }
        else{
            (*v).direction = GAUCHE;
            (*v).colonne = (*v).colonne - 1;
        }
        break;

    /*=============================== ENTREE NORD ==============================*/
    case VOITURE_09:    // à droite : vers l'ouest
        if((*v).ligne < 4){
            (*v).direction = BAS;
            (*v).ligne = (*v).ligne + 1;
        }
        else{
            (*v).direction = GAUCHE;
            (*v).colonne = (*v).colonne - 1;
        }
        break;

    case VOITURE_10:    // tout droit : vers le sud
        (*v).direction = BAS;
        (*v).ligne = (*v).ligne + 1;
        break;

    case VOITURE_11:    // à gauche : vers l'est
        if((*v).ligne < 5){
            (*v).direction = BAS;
            (*v).ligne = (*v).ligne + 1;
        }
        else{
            (*v).direction = DROITE;
            (*v).colonne = (*v).colonne + 1;
        }
        break;

    case VOITURE_12:    // demi-tour : vers le nord
        if((*v).colonne == 4 && (*v).ligne < 5){
            (*v).direction = BAS;
            (*v).ligne = (*v).ligne + 1;
        }
        else if((*v).colonne == 4){
            (*v).direction = DROITE;
            (*v).colonne = (*v).colonne + 1;
        }
        else{
            (*v).direction = HAUT;
            (*v).ligne = (*v).ligne - 1;
        }
        break;

    /*=============================== ENTREE EST ===============================*/
    case VOITURE_13:    // à droite : vers le nord
        if((*v).colonne > 5){
            (*v).direction = GAUCHE;
            (*v).colonne = (*v).colonne - 1;
        }
        else{
            (*v).direction = HAUT;
            (*v).ligne = (*v).ligne - 1;
        }
        break;

    case VOITURE_14:    // tout droit : vers l'ouest
        (*v).direction = GAUCHE;
        (*v).colonne = (*v).colonne - 1;
        break;

    case VOITURE_15:    // à gauche : vers le sud
        if((*v).colonne > 4){
            (*v).direction = GAUCHE;
            (*v).colonne = (*v).colonne - 1;
        }
        else{
            (*v).direction = BAS;
            (*v).ligne = (*v).ligne + 1;
        }
        break;

    case VOITURE_16:    // demi-tour : vers l'est
        if((*v).ligne == 4 && (*v).colonne > 4){
            (*v).direction = GAUCHE;
            (*v).colonne = (*v).colonne - 1;
        }
        else if((*v).ligne == 4){
            (*v).direction = BAS;
            (*v).ligne = (*v).ligne + 1;
        }
        else{
            (*v).direction = DROITE;
            (*v).colonne = (*v).colonne + 1;
        }
        break;
    }

    /* sortie de la grille */
    if((*v).ligne < 0 || (*v).ligne >= N || (*v).colonne < 0 || (*v).colonne >= N){
        (*v).actif = 0;
    }
}

/*===================================================================================================================*/
/*                                        FONCTION DE RECUL DU VEHICULE                                              */
/*===================================================================================================================*/

int deplacer_voiture_recul(Vehicule *v)
{
    //impossible de reculer si l'historique est vide
    if ((*v).nb_pas == 0)
    {
        return 0;
    }

    Pas cible = (*v).histo[(*v).nb_pas - 1];
    if (!pieton_autoriser_entree_vehicule(v, cible.colonne, cible.ligne))
    {
        return 0;
    }

    //restaure la derniere position et direction enregistrees dans l'historique
    (*v).nb_pas--;
    (*v).ligne = (*v).histo[(*v).nb_pas].ligne;
    (*v).colonne = (*v).histo[(*v).nb_pas].colonne;
    (*v).direction = (*v).histo[(*v).nb_pas].direction;

    pieton_maj_reservation_vehicule(v);

    return 1;
}
/*===================================================================================================================*/
/*                                      FONCTION D'AFFICHAGE D'UNE VOITURE                                           */
/*===================================================================================================================*/

void affiche_voiture(SDL_Renderer *renderer, Vehicule *v)
{
    SDL_Rect dest = { (*v).colonne * CELL_SIZE, (*v).ligne * CELL_SIZE, CELL_SIZE, CELL_SIZE};
    SDL_RenderCopy(renderer, textures[(*v).type][(*v).direction], NULL, &dest);

}
