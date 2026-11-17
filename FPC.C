#include <stdio.h>
#include "Chess__Fcts.h"

int main()
{
    char plateau[TAILLE_PLATEAU][TAILLE_PLATEAU];
    initialiser_plateau(plateau);
    printf("-=-=-=-=- Jeu Echecs -=-=-=-=-");
    afficher_plateau(plateau);
    return 0;
}