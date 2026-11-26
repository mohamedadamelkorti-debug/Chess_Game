#include <stdio.h>
#include <stdlib.h>
#include "Chess__Fcts.h"

int main(void)
{
    Jeu *partie = malloc(sizeof(Jeu));
    if (partie == NULL)
    {
        fprintf(stderr, "Erreur d'allocation memoire.\n");
        return 1;
    }
    initialiser_jeu(partie);
    free(partie);
    return 0;
}