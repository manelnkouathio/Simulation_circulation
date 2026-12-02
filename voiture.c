#include<stdio.h>
#include<stdlib.h>

#include<SDL2/SDL.h>
#include<math.h>


//Définition des variables des voitures
typedef enum {HAUT, DROITE, BAS, GAUCHE} Direction;

typedef enum {
    VOITURE_01, VOITURE_02, VOITURE_03, VOITURE_04,
    VOITURE_05, VOITURE_06, VOITURE_07, VOITURE_08,
    VOITURE_09, VOITURE_10, VOITURE_11, VOITURE_12,
    VOITURE_13, VOITURE_14, VOITURE_15, VOITURE_16,
    POLICE, AMBULANCE,
} TypeVehicule;

typedef enum {ROULE, ARRET } Etat;

//Définition de la structure de l'objet Voiture

typedef struct {
    int          actif;      /* 1 = présent dans la simulation */
    TypeVehicule type;       /* choisit le type du vehicule */
    Direction    direction;  /* choisit l'orientation de l'image et le sens du déplacement */
    float        x, y;       /* position en pixels (coin haut-gauche du sprite) */
    float        vitesse;    /* pixels par image */
    Etat         etat;       /* roule ou arrêté (feu, piéton, etc.) */
} Vehicule;

int main(int argc, char *argv[]){
    
}


