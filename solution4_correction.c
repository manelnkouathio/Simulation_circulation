#include <stdio.h>
#include <stdlib.h>

#include <SDL2/SDL.h>
#include "solution4_correction.h"

static int solution_active = 0;

/*===================================================================================================================*/
/*                                       Fonctions d'activation de la Solution                                       */
/*===================================================================================================================*/

void anneau_set_actif4(int actif)
{
    solution_active = actif;
}

int anneau_est_actif4(void)
{
    return solution_active;
    }

    /*===================================================================================================================*/
    /*                                       Fonctions de détection de l'interblocage                                    */
    /*===================================================================================================================*/
    