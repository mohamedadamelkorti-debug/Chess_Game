#include <stdio.h>
#include "Chess__Fcts.h"

/* Majuscule --> Piece Blanche */
/* Minuscule --> Piece Noire */
/*REPRESENTATION DES PIECES D'ECHECS :
    K , k : Roi.
    Q , q : Dame.
    R , r : Tour.
    B , b : Fou.
    N , n : Cavalier.
    P , p : Pion.
    .     : Case vide.
*/

void initialiser_plateau(char plateau[TAILLE_PLATEAU][TAILLE_PLATEAU])
{
    char pst_initiale[TAILLE_PLATEAU][TAILLE_PLATEAU + 1] =
        {
            "rnbqkbnr",
            "pppppppp",
            "........",
            "........",
            "........",
            "........",
            "PPPPPPPP",
            "RNBQKBNR"};
    int ligne, colonne;
    for (ligne = 0; ligne < TAILLE_PLATEAU; ligne++)
    {
        for (colonne = 0; colonne < TAILLE_PLATEAU; colonne++)
        {
            plateau[ligne][colonne] = pst_initiale[ligne][colonne];
        }
    }
}

void afficher_plateau(char plateau[TAILLE_PLATEAU][TAILLE_PLATEAU])
{
    int ligne, colonne;
    printf("\n");
    printf("     a b c d e f g h\n");
    for (ligne = 0; ligne < TAILLE_PLATEAU; ligne++)
    {
        printf(" %d | ", 8 - ligne);
        for (colonne = 0; colonne < TAILLE_PLATEAU; colonne++)
        {
            printf("%c ", plateau[ligne][colonne]);
        }
        printf("| %d\n", 8 - ligne);
    }
    printf("     a b c d e f g h\n\n");
}

int estPiece(char piece)
{
    if (piece == 'K' || piece == 'k' ||
        piece == 'Q' || piece == 'q' ||
        piece == 'R' || piece == 'r' ||
        piece == 'B' || piece == 'b' ||
        piece == 'N' || piece == 'n' ||
        piece == 'P' || piece == 'p')
    {
        return 1;
    }
    return 0;
}

int estBlanc(char piece)
{
    if (piece >= 'A' && piece <= 'Z' && estPiece(piece))
    {
        return 1;
    }
    return 0;
}

int estNoir(char piece)
{
    if (piece >= 'a' && piece <= 'z' && estPiece(piece))
    {
        return 1;
    }
    return 0;
}