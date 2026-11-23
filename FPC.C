#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Chess__Fcts.h"

int main()
{
    Jeu *partie = malloc(sizeof(Jeu));
    if (partie == NULL)
    {
        printf("Erreur d'allocation memoire.\n");
        return 1;
    }
    int ligne_depart, colonne_depart;
    int ligne_arrivee, colonne_arrivee;
    char mouvement[10];
    intialisation_jeu(partie);
    afficher_scores(partie);
    while (1)
    {
        afficher_plateau(partie->plateau);
        if (partie->couleur_actuelle == BLANC)
        {
            printf("\nTour des blancs.\n");
        }
        else
        {
            printf("\nTour des noirs.\n");
        }
        printf("\nEntrez votre mouvement (ex: e2->e4) : ");
        if (fgets(mouvement, sizeof(mouvement), stdin) == NULL)
        {
            printf("Erreur de lecture.\n");
            continue;
        }
        if (strchr(mouvement, '\n') == NULL)
        {
            int c;
            while ((c = getchar()) != '\n' && c != EOF)
                ;
            printf("Erreur : Mouvement trop long.\n");
            continue;
        }
        if (strlen(mouvement) != 6 ||
            mouvement[0] < 'a' || mouvement[0] > 'h' ||
            mouvement[1] < '1' || mouvement[1] > '8' ||
            mouvement[2] != '-' ||
            mouvement[3] != '>' ||
            mouvement[4] < 'a' || mouvement[4] > 'h' ||
            mouvement[5] < '1' || mouvement[5] > '8')
        {
            printf("Erreur : Format invalide. Exemple : e2->e4\n");
            continue;
        }
        colonne_depart = mouvement[0] - 'a';
        ligne_depart = '8' - mouvement[1];
        colonne_arrivee = mouvement[4] - 'a';
        ligne_arrivee = '8' - mouvement[5];
    }
    free(partie);
    return 0;
}