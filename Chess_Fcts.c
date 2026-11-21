#include <stdio.h>
#include <math.h>
#include <stdlib.h>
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

/* Etape 1 : Intialisation et Affichage */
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

/* Etape 2 : Ensemble des tests */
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

int estInclu(
    int ligne_depart,
    int colonne_depart,
    int ligne_arrivee,
    int colonne_arrivee)
{
    if (ligne_depart < 0 || ligne_depart >= TAILLE_PLATEAU ||
        colonne_depart < 0 || colonne_depart >= TAILLE_PLATEAU ||
        ligne_arrivee < 0 || ligne_arrivee >= TAILLE_PLATEAU ||
        colonne_arrivee < 0 || colonne_arrivee >= TAILLE_PLATEAU)
    {
        return 0;
    }
    return 1;
}

/* Etape 3 : Ensemble des mouvements des pieces */
int mouvement_pion(
    char plateau[TAILLE_PLATEAU][TAILLE_PLATEAU],
    int ligne_depart,
    int colonne_depart,
    int ligne_arrivee,
    int colonne_arrivee)
{
    char pion, destination;
    int direction, ligne_initiale;
    if (!estInclu(ligne_depart, colonne_depart, ligne_arrivee, colonne_arrivee))
        return 0;
    pion = plateau[ligne_depart][colonne_depart];
    destination = plateau[ligne_arrivee][colonne_arrivee];
    if (pion != 'P' && pion != 'p')
    {
        return 0;
    }
    if (pion == 'P')
    {
        direction = -1;
        ligne_initiale = 6;
    }
    else
    {
        direction = 1;
        ligne_initiale = 1;
    }
    if ((pion == 'P' && estBlanc(destination)) ||
        (pion == 'p' && estNoir(destination)))
    {
        return 0;
    }
    if (colonne_depart == colonne_arrivee)
    {
        if (destination != CASE_VIDE)
        {
            return 0;
        }
        if (ligne_arrivee == ligne_depart + direction)
        {
            return 1;
        }
        if (ligne_depart == ligne_initiale &&
            ligne_arrivee == ligne_depart + (2 * direction) &&
            plateau[ligne_depart + direction][colonne_depart] == CASE_VIDE)
        {
            return 1;
        }
    }
    if ((colonne_arrivee == colonne_depart - 1 ||
         colonne_arrivee == colonne_depart + 1) &&
        ligne_arrivee == ligne_depart + direction &&
        destination != CASE_VIDE)
    {
        if ((pion == 'P' && estNoir(destination)) ||
            (pion == 'p' && estBlanc(destination)))
        {
            return 1;
        }
    }
    return 0;
}

int mouvement_Tour(char plateau[TAILLE_PLATEAU][TAILLE_PLATEAU], int ligne_depart, int colonne_depart, int ligne_arrivee, int colonne_arrivee)
{
    char tour, destination;
    int direction;
    if (!estInclu(ligne_depart, colonne_depart, ligne_arrivee, colonne_arrivee))
        return 0;
    tour = plateau[ligne_depart][colonne_depart];
    destination = plateau[ligne_arrivee][colonne_arrivee];
    if (tour != 'R' && tour != 'r')
    {
        return 0;
    }
    if (colonne_arrivee == colonne_depart && ligne_arrivee == ligne_depart)
    {
        return 0;
    }
    if (colonne_arrivee == colonne_depart)
    {
        if (ligne_arrivee > ligne_depart)
            direction = 1;
        else
            direction = -1;
        for (int i = ligne_depart + direction; i != ligne_arrivee; i += direction)
        {
            if (plateau[i][colonne_arrivee] != CASE_VIDE)
            {
                return 0;
            }
        }
    }
    else if (ligne_arrivee == ligne_depart)
    {
        if (colonne_arrivee > colonne_depart)
            direction = 1;
        else
            direction = -1;
        for (int i = colonne_depart + direction; i != colonne_arrivee; i += direction)
        {
            if (plateau[ligne_arrivee][i] != CASE_VIDE)
            {
                return 0;
            }
        }
    }
    else
    {
        return 0;
    }
    if ((tour == 'R' && estBlanc(destination)) ||
        (tour == 'r' && estNoir(destination)))
    {
        return 0;
    }
    return 1;
}

int mouvement_Fou(char plateau[TAILLE_PLATEAU][TAILLE_PLATEAU], int ligne_depart, int colonne_depart, int ligne_arrivee, int colonne_arrivee)
{
    char fou, destination;
    int ligne_direction, colonne_direction;
    if (!estInclu(ligne_depart, colonne_depart, ligne_arrivee, colonne_arrivee))
        return 0;
    fou = plateau[ligne_depart][colonne_depart];
    destination = plateau[ligne_arrivee][colonne_arrivee];
    if (fou != 'B' && fou != 'b')
    {
        return 0;
    }
    if (colonne_arrivee == colonne_depart ||
        ligne_arrivee == ligne_depart)
    {
        return 0;
    }
    if (abs(ligne_arrivee - ligne_depart) != abs(colonne_arrivee - colonne_depart))
        return 0;
    if (ligne_arrivee < ligne_depart && colonne_arrivee > colonne_depart)
    {
        ligne_direction = -1;
        colonne_direction = 1;
        for (int i = ligne_depart + ligne_direction, j = colonne_depart + colonne_direction;
             i != ligne_arrivee || j != colonne_arrivee; i += ligne_direction, j += colonne_direction)
        {
            if (plateau[i][j] != CASE_VIDE)
            {
                return 0;
            }
        }
    }
    else if (ligne_arrivee < ligne_depart && colonne_arrivee < colonne_depart)
    {
        ligne_direction = -1;
        colonne_direction = -1;
        for (int i = ligne_depart + ligne_direction, j = colonne_depart + colonne_direction;
             i != ligne_arrivee || j != colonne_arrivee; i += ligne_direction, j += colonne_direction)
        {
            if (plateau[i][j] != CASE_VIDE)
            {
                return 0;
            }
        }
    }
    else if (ligne_arrivee > ligne_depart && colonne_arrivee > colonne_depart)
    {
        ligne_direction = 1;
        colonne_direction = 1;
        for (int i = ligne_depart + ligne_direction, j = colonne_depart + colonne_direction;
             i != ligne_arrivee || j != colonne_arrivee; i += ligne_direction, j += colonne_direction)
        {
            if (plateau[i][j] != CASE_VIDE)
            {
                return 0;
            }
        }
    }
    else if (ligne_arrivee > ligne_depart && colonne_arrivee < colonne_depart)
    {
        ligne_direction = 1;
        colonne_direction = -1;
        for (int i = ligne_depart + ligne_direction, j = colonne_depart + colonne_direction;
             i != ligne_arrivee || j != colonne_arrivee; i += ligne_direction, j += colonne_direction)
        {
            if (plateau[i][j] != CASE_VIDE)
            {
                return 0;
            }
        }
    }
    if ((fou == 'B' && estBlanc(destination)) ||
        (fou == 'b' && estNoir(destination)))
    {
        return 0;
    }
    return 1;
}

int mouvement_Cavalier(char plateau[TAILLE_PLATEAU][TAILLE_PLATEAU], int ligne_depart, int colonne_depart, int ligne_arrivee, int colonne_arrivee)
{
    char cavalier, destination;
    if (!estInclu(ligne_depart, colonne_depart, ligne_arrivee, colonne_arrivee))
        return 0;
    cavalier = plateau[ligne_depart][colonne_depart];
    destination = plateau[ligne_arrivee][colonne_arrivee];
    if (cavalier != 'N' && cavalier != 'n')
    {
        return 0;
    }
    if ((abs(ligne_arrivee - ligne_depart) != 1 || abs(colonne_arrivee - colonne_depart) != 2) &&
        (abs(ligne_arrivee - ligne_depart) != 2 || abs(colonne_arrivee - colonne_depart) != 1))
    {
        return 0;
    }
    if ((cavalier == 'n' && estNoir(destination)) ||
        (cavalier == 'N' && estBlanc(destination)))
    {
        return 0;
    }
    return 1;
}

int mouvement_Dame(char plateau[TAILLE_PLATEAU][TAILLE_PLATEAU], int ligne_depart, int colonne_depart, int ligne_arrivee, int colonne_arrivee)
{
    char dame, destination;
    int direction, ligne_direction, colonne_direction;
    if (!estInclu(ligne_depart, colonne_depart, ligne_arrivee, colonne_arrivee))
        return 0;
    dame = plateau[ligne_depart][colonne_depart];
    destination = plateau[ligne_arrivee][colonne_arrivee];
    if (dame != 'Q' && dame != 'q')
    {
        return 0;
    }
    if (colonne_arrivee == colonne_depart && ligne_arrivee == ligne_depart)
    {
        return 0;
    }
    if (colonne_arrivee == colonne_depart)
    {
        if (ligne_arrivee > ligne_depart)
            direction = 1;
        else
            direction = -1;
        for (int i = ligne_depart + direction; i != ligne_arrivee; i += direction)
        {
            if (plateau[i][colonne_arrivee] != CASE_VIDE)
            {
                return 0;
            }
        }
    }
    else if (ligne_arrivee == ligne_depart)
    {
        if (colonne_arrivee > colonne_depart)
            direction = 1;
        else
            direction = -1;
        for (int i = colonne_depart + direction; i != colonne_arrivee; i += direction)
        {
            if (plateau[ligne_arrivee][i] != CASE_VIDE)
            {
                return 0;
            }
        }
    }
    if (colonne_arrivee != colonne_depart && ligne_arrivee != ligne_depart)
    {
        if (abs(ligne_arrivee - ligne_depart) != abs(colonne_arrivee - colonne_depart))
            return 0;
        if (ligne_arrivee < ligne_depart && colonne_arrivee > colonne_depart)
        {
            ligne_direction = -1;
            colonne_direction = 1;
            for (int i = ligne_depart + ligne_direction, j = colonne_depart + colonne_direction;
                 i != ligne_arrivee || j != colonne_arrivee; i += ligne_direction, j += colonne_direction)
            {
                if (plateau[i][j] != CASE_VIDE)
                {
                    return 0;
                }
            }
        }
        else if (ligne_arrivee < ligne_depart && colonne_arrivee < colonne_depart)
        {
            ligne_direction = -1;
            colonne_direction = -1;
            for (int i = ligne_depart + ligne_direction, j = colonne_depart + colonne_direction;
                 i != ligne_arrivee || j != colonne_arrivee; i += ligne_direction, j += colonne_direction)
            {
                if (plateau[i][j] != CASE_VIDE)
                {
                    return 0;
                }
            }
        }
        else if (ligne_arrivee > ligne_depart && colonne_arrivee > colonne_depart)
        {
            ligne_direction = 1;
            colonne_direction = 1;
            for (int i = ligne_depart + ligne_direction, j = colonne_depart + colonne_direction;
                 i != ligne_arrivee || j != colonne_arrivee; i += ligne_direction, j += colonne_direction)
            {
                if (plateau[i][j] != CASE_VIDE)
                {
                    return 0;
                }
            }
        }
        else if (ligne_arrivee > ligne_depart && colonne_arrivee < colonne_depart)
        {
            ligne_direction = 1;
            colonne_direction = -1;
            for (int i = ligne_depart + ligne_direction, j = colonne_depart + colonne_direction;
                 i != ligne_arrivee || j != colonne_arrivee; i += ligne_direction, j += colonne_direction)
            {
                if (plateau[i][j] != CASE_VIDE)
                {
                    return 0;
                }
            }
        }
    }
    if ((dame == 'q' && estNoir(destination)) ||
        (dame == 'Q' && estBlanc(destination)))
    {
        return 0;
    }
    return 1;
}

int mouvement_Roi(char plateau[TAILLE_PLATEAU][TAILLE_PLATEAU], int ligne_depart, int colonne_depart, int ligne_arrivee, int colonne_arrivee)
{
    char roi, destination;
    if (!estInclu(ligne_depart, colonne_depart, ligne_arrivee, colonne_arrivee))
        return 0;
    roi = plateau[ligne_depart][colonne_depart];
    destination = plateau[ligne_arrivee][colonne_arrivee];
    if (roi != 'K' && roi != 'k')
    {
        return 0;
    }
    if ((abs(ligne_arrivee - ligne_depart) == 0 && abs(colonne_arrivee - colonne_depart) == 0) ||
        (abs(ligne_arrivee - ligne_depart) > 1 || abs(colonne_arrivee - colonne_depart) > 1))
    {
        return 0;
    }
    if ((roi == 'k' && estNoir(destination)) ||
        (roi == 'K' && estBlanc(destination)))
    {
        return 0;
    }
    return 1;
}

/* Etape 5 : Movements speciaux */
int peutRoquer(Jeu *partie, int cote)
{
}