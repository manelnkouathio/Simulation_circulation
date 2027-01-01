/* Interface.c
    Ce code permet la création de la fenêtre principale du projet en 2d avec les options suivants :

    - Creation de la fenêtre principale
    - Creation du terrain (route, herbes...)
    - Affichage à l'écran
*/


#include <SDL2/SDL.h>
#include <math.h>
#include "interface.h"

//variable d'etat de l'affichage du rond-point (0 = visuel classique, 1 = rond-point)
static int affichage_rond_point = 0;

/*===================================================================================================================*/
/*                                      FONCTION DE CREATION DU CERCLE PRINCIPAL                                     */
/*===================================================================================================================*/
void fill_circle(SDL_Renderer *renderer, int cx, int cy, int radius) {
    for (int dy = -radius; dy <= radius; dy++) {
        int dx = (int)sqrt((double)(radius * radius - dy * dy));
        SDL_RenderDrawLine(renderer, cx - dx, cy + dy, cx + dx, cy + dy);
    }
}

/*===================================================================================================================*/
/*                                FONCTION DE BASCULE DE L'AFFICHAGE DU ROND-POINT                                    */
/*===================================================================================================================*/
void basculer_affichage_rond_point(void)
{
    //alterne entre le visuel classique et le visuel rond-point
    affichage_rond_point = !affichage_rond_point;
}

/*===================================================================================================================*/
/*                                   FONCTION DE DESSIN D'UN CERCLE POINTILLE                                        */
/*===================================================================================================================*/
static void dessiner_cercle_pointille(SDL_Renderer *renderer, int cx, int cy, int radius, SDL_Color couleur)
{
    const double pi = 3.14159265358979323846;

    SDL_SetRenderDrawColor(renderer, couleur.r, couleur.g, couleur.b, couleur.a);

    //dessine des arcs courts pour former un marquage discontinu autour du rond-point
    for (int angle = 0; angle < 360; angle += 15)
    {
        for (int pas = 0; pas < 7; pas++)
        {
            double a1 = (angle + pas) * pi / 180.0;
            double a2 = (angle + pas + 1) * pi / 180.0;
            int x1 = cx + (int)(radius * cos(a1));
            int y1 = cy + (int)(radius * sin(a1));
            int x2 = cx + (int)(radius * cos(a2));
            int y2 = cy + (int)(radius * sin(a2));
            SDL_RenderDrawLine(renderer, x1, y1, x2, y2);
            SDL_RenderDrawLine(renderer, x1, y1 + 1, x2, y2 + 1);
        }
    }
}


/*===================================================================================================================*/
/*                                       FONCTION DE CREATION DU TERRAIN                                             */
/*===================================================================================================================*/
void dessiner_terrain(SDL_Renderer *renderer){
     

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

    //Creation du rond point ou du visuel classique selon la touche V
    int cx = CELL_SIZE * 5;
    int cy = CELL_SIZE * 5;

    if (affichage_rond_point)
    {
        //bord exterieur de la chaussee
        SDL_SetRenderDrawColor(renderer, 35, 35, 35, 255);
        fill_circle(renderer, cx, cy, 108);

        //chaussee circulaire
        SDL_SetRenderDrawColor(renderer, 60, 60, 60, 255);
        fill_circle(renderer, cx, cy, 104);

        //marquage discontinu de la voie circulaire
        SDL_Color marquage = {220, 220, 210, 255};
        dessiner_cercle_pointille(renderer, cx, cy, 68, marquage);

        //bord interieur autour de l'ilot central
        SDL_SetRenderDrawColor(renderer, 35, 35, 35, 255);
        fill_circle(renderer, cx, cy, 30);

        //ilot central vegetal
        SDL_SetRenderDrawColor(renderer, 67, 160, 71, 255);
        fill_circle(renderer, cx, cy, 26);
    }
    else
    {
        //visuel classique : petit ilot central au milieu du carrefour
        SDL_SetRenderDrawColor(renderer, 149, 165, 166, 255);
        fill_circle(renderer, cx, cy, 25);
        SDL_SetRenderDrawColor(renderer, 46, 204, 113, 255);
        fill_circle(renderer, cx, cy, 20);
    }

    //Creation du passage clouté (cote nord)
    for (int i = 3; i<11; i++){

        SDL_Rect passage = {CELL_SIZE * 3 + i * CELL_SIZE/4 + 25, 2 * CELL_SIZE, CELL_SIZE/11, CELL_SIZE * 59/60 };

        SDL_SetRenderDrawColor(renderer, 241, 240, 234, 255);
        SDL_RenderFillRect(renderer, &passage);

    }

    //Creation du passage clouté (cote sud)
    for (int i = 3; i<11; i++){

        SDL_Rect passage = {CELL_SIZE * 3 + i * CELL_SIZE/4 + 25, 7 * CELL_SIZE, CELL_SIZE/11, CELL_SIZE * 59/60 };

        SDL_SetRenderDrawColor(renderer, 241, 240, 234, 255);
        SDL_RenderFillRect(renderer, &passage);

    }

    //Creation du passage clouté (cote est)
    for (int j = 3; j<11; j++){

        SDL_Rect passage = {7 * CELL_SIZE ,CELL_SIZE * 3 + j * CELL_SIZE/4 + 25, CELL_SIZE * 59/60 , CELL_SIZE/11};

        SDL_SetRenderDrawColor(renderer, 241, 240, 234, 255);
        SDL_RenderFillRect(renderer, &passage);

    }

    //Creation du passage clouté (cote ouest)
    for (int j = 3; j<11; j++){

        SDL_Rect passage = {2 * CELL_SIZE ,CELL_SIZE * 3 + j * CELL_SIZE/4 + 25, CELL_SIZE * 59/60 , CELL_SIZE/11};

        SDL_SetRenderDrawColor(renderer, 241, 240, 234, 255);
        SDL_RenderFillRect(renderer, &passage);

    }

}

