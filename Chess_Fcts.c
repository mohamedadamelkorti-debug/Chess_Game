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

/* Etape 2 : Intialisation et Affichage */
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

void initialiser_jeu(Jeu *partie)
{
    if (partie == NULL)
        return;
    partie->deplaceRoi_blanc = 0;
    partie->deplaceRoi_noir = 0;
    partie->deplaceTour_blancDame = 0;
    partie->deplaceTour_blancRoi = 0;
    partie->deplaceTour_noirDame = 0;
    partie->deplaceTour_noirRoi = 0;
    partie->score_blanc = 0;
    partie->score_noir = 0;
    partie->promotionRequired = 0;
    partie->promotionEnCours = 0;
    partie->priseEnPassantPossible = 0;
    partie->couleur_actuelle = BLANC;
    initialiser_plateau(partie->plateau);
}

int lancer_partie(Jeu *partie, Compteur *compte)
{
    if (partie->promotionEnCours)
    {
        char choix = recevoir_promotion(partie);
        if (choix == '\0')
            return EN_ATTENTE;
        if (!promouvoirPion(partie,
                            partie->positionPromotion.ligne,
                            partie->positionPromotion.colonne,
                            choix))
            return EN_ATTENTE;
        partie->promotionRequired = 0;
        partie->promotionEnCours = 0;
        return EN_ATTENTE;
    }
    if (echecEtMat(partie, partie->couleur_actuelle))
    {
        return -partie->couleur_actuelle;
    }
    if (pat(partie, partie->couleur_actuelle) ||
        materielInsuffisant(partie, compte))
    {
        return NULLE;
    }
    Position positionDebut, positionArrivee;
    int tst = recevoir_deplacement(&positionDebut, &positionArrivee);
    if (tst == 1)
    {
        if (!deplacement(partie,
                         positionDebut.ligne, positionDebut.colonne,
                         positionArrivee.ligne, positionArrivee.colonne))
        {
            return EN_ATTENTE;
        }
    }
    else if (tst == 0)
    {
        return QUITTER;
    }
    else if (tst == EN_ATTENTE)
    {
        return EN_ATTENTE;
    }
    else
    {
        return ERREUR;
    }
    return EN_ATTENTE;
}

/* Etape 3 : Ensemble des tests */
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

void scanner(Jeu *partie, Compteur *compte)
{
    int i, j;
    compte->comptDame_Noir = 0;
    compte->comptTour_Noir = 0;
    compte->comptFou_Noir = 0;
    compte->comptCavalier_Noir = 0;
    compte->comptPion_Noir = 0;
    compte->comptDame_Blanc = 0;
    compte->comptTour_Blanc = 0;
    compte->comptFou_Blanc = 0;
    compte->comptCavalier_Blanc = 0;
    compte->comptPion_Blanc = 0;
    for (i = 0; i < TAILLE_PLATEAU; i++)
    {
        for (j = 0; j < TAILLE_PLATEAU; j++)
        {
            if (estPiece(partie->plateau[i][j]))
            {
                switch (partie->plateau[i][j])
                {
                case 'P':
                case 'p':
                    (estNoir(partie->plateau[i][j])) ? compte->comptPion_Noir++ : compte->comptPion_Blanc++;
                    break;
                case 'R':
                case 'r':
                    (estNoir(partie->plateau[i][j])) ? compte->comptTour_Noir++ : compte->comptTour_Blanc++;
                    break;
                case 'B':
                case 'b':
                    (estNoir(partie->plateau[i][j])) ? compte->comptFou_Noir++ : compte->comptFou_Blanc++;
                    if (compte->comptFou_Noir == 1)
                    {
                        compte->fouNoir_pst.ligne = i;
                        compte->fouNoir_pst.colonne = j;
                    }
                    if (compte->comptFou_Blanc == 1)
                    {
                        compte->fouBlanc_pst.ligne = i;
                        compte->fouBlanc_pst.colonne = j;
                    }
                    break;
                case 'N':
                case 'n':
                    (estNoir(partie->plateau[i][j])) ? compte->comptCavalier_Noir++ : compte->comptCavalier_Blanc++;
                    break;
                case 'Q':
                case 'q':
                    (estNoir(partie->plateau[i][j])) ? compte->comptDame_Noir++ : compte->comptDame_Blanc++;
                    break;
                default:
                    break;
                }
            }
        }
    }
}

/* Etape 4 : Ensemble des mouvements des pieces */
int mouvement_Pion(
    char plateau[TAILLE_PLATEAU][TAILLE_PLATEAU],
    int ligne_depart,
    int colonne_depart,
    int ligne_arrivee,
    int colonne_arrivee,
    Jeu *partie)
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
    if (partie->priseEnPassantPossible &&
        destination == CASE_VIDE &&
        colonne_arrivee != colonne_depart &&
        ligne_arrivee == ligne_depart + direction &&
        partie->positionPionEnPassant.ligne == ligne_depart &&
        partie->positionPionEnPassant.colonne == colonne_arrivee)
    {
        char pion_capture = plateau[ligne_depart][colonne_arrivee];

        if ((pion == 'P' && pion_capture == 'p') ||
            (pion == 'p' && pion_capture == 'P'))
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

/* Etape 5 : Movements speciaux et mecaniques de jeu*/
void capturementScore(Jeu *partie, char piece)
{
    switch (piece)
    {
    case 'P':
    case 'p':
        if (partie->couleur_actuelle == BLANC)
        {
            partie->score_blanc += 1;
        }
        else if (partie->couleur_actuelle == NOIR)
        {
            partie->score_noir += 1;
        }
        break;
    case 'R':
    case 'r':
        if (partie->couleur_actuelle == BLANC)
        {
            partie->score_blanc += 5;
        }
        else if (partie->couleur_actuelle == NOIR)
        {
            partie->score_noir += 5;
        }
        break;
    case 'B':
    case 'b':
        if (partie->couleur_actuelle == BLANC)
        {
            partie->score_blanc += 3;
        }
        else if (partie->couleur_actuelle == NOIR)
        {
            partie->score_noir += 3;
        }
        break;
    case 'N':
    case 'n':
        if (partie->couleur_actuelle == BLANC)
        {
            partie->score_blanc += 3;
        }
        else if (partie->couleur_actuelle == NOIR)
        {
            partie->score_noir += 3;
        }
        break;
    case 'Q':
    case 'q':
        if (partie->couleur_actuelle == BLANC)
        {
            partie->score_blanc += 9;
        }
        else if (partie->couleur_actuelle == NOIR)
        {
            partie->score_noir += 9;
        }
        break;
    default:
        break;
    }
}

int deplacement(Jeu *partie, int ligne_depart, int colonne_depart, int ligne_arrivee, int colonne_arrivee)
{
    if (!estInclu(ligne_depart, colonne_depart, ligne_arrivee, colonne_arrivee))
        return 0;
    if (partie->promotionRequired)
        return 0;
    char piece = partie->plateau[ligne_depart][colonne_depart];
    char destination = partie->plateau[ligne_arrivee][colonne_arrivee];
    if (partie->couleur_actuelle == BLANC && !estBlanc(piece))
        return 0;
    if (partie->couleur_actuelle == NOIR && !estNoir(piece))
        return 0;
    if ((piece == 'K' || piece == 'k') &&
        ligne_arrivee == ligne_depart &&
        abs(colonne_arrivee - colonne_depart) == 2)
    {
        int cote;
        if (colonne_arrivee == 6)
            cote = ROI;
        else if (colonne_arrivee == 2)
            cote = DAME;
        else
            return 0;
        if (peutRoquer(partie, cote))
        {
            partie->priseEnPassantPossible = 0;
            effectuerRoque(partie, cote);
            return 1;
        }
        return 0;
    }
    if (!mouvementSecurise(partie, ligne_depart, colonne_depart, ligne_arrivee, colonne_arrivee))
    {
        return 0;
    }
    int prise_en_passant = 0;
    if ((piece == 'P' || piece == 'p') &&
        destination == CASE_VIDE &&
        colonne_depart != colonne_arrivee &&
        partie->priseEnPassantPossible &&
        partie->positionPionEnPassant.ligne == ligne_depart &&
        partie->positionPionEnPassant.colonne == colonne_arrivee)
    {
        prise_en_passant = 1;
    }
    partie->priseEnPassantPossible = 0;
    if (piece == 'K')
    {
        partie->deplaceRoi_blanc = 1;
    }
    else if (piece == 'k')
    {
        partie->deplaceRoi_noir = 1;
    }
    if (piece == 'R' && ligne_depart == 7 && colonne_depart == 7)
    {
        partie->deplaceTour_blancRoi = 1;
    }
    else if (piece == 'R' && ligne_depart == 7 && colonne_depart == 0)
    {
        partie->deplaceTour_blancDame = 1;
    }
    else if (piece == 'r' && ligne_depart == 0 && colonne_depart == 7)
    {
        partie->deplaceTour_noirRoi = 1;
    }
    else if (piece == 'r' && ligne_depart == 0 && colonne_depart == 0)
    {
        partie->deplaceTour_noirDame = 1;
    }
    if (prise_en_passant)
    {
        char pion_capture = partie->plateau[ligne_depart][colonne_arrivee];
        capturementScore(partie, pion_capture);
        partie->plateau[ligne_depart][colonne_arrivee] = CASE_VIDE;
    }
    else if (estPiece(destination))
    {
        capturementScore(partie, destination);
    }
    if (destination == 'R')
    {
        if (ligne_arrivee == 7 && colonne_arrivee == 7)
            partie->deplaceTour_blancRoi = 1;
        else if (ligne_arrivee == 7 && colonne_arrivee == 0)
            partie->deplaceTour_blancDame = 1;
    }
    else if (destination == 'r')
    {
        if (ligne_arrivee == 0 && colonne_arrivee == 7)
            partie->deplaceTour_noirRoi = 1;
        else if (ligne_arrivee == 0 && colonne_arrivee == 0)
            partie->deplaceTour_noirDame = 1;
    }
    if ((piece == 'P' && ligne_arrivee == 0) ||
        (piece == 'p' && ligne_arrivee == 7))
    {
        partie->promotionRequired = 1;
        partie->positionPromotion.ligne = ligne_arrivee;
        partie->positionPromotion.colonne = colonne_arrivee;
        partie->promotionEnCours = 1;
    }
    if ((piece == 'P' || piece == 'p') && abs(ligne_arrivee - ligne_depart) == 2)
    {
        partie->priseEnPassantPossible = 1;
        partie->positionPionEnPassant.ligne = ligne_arrivee;
        partie->positionPionEnPassant.colonne = colonne_arrivee;
    }
    partie->plateau[ligne_arrivee][colonne_arrivee] = piece;
    partie->plateau[ligne_depart][colonne_depart] = CASE_VIDE;
    partie->couleur_actuelle *= -1;
    return 1;
}

int estAttaque(char plateau[TAILLE_PLATEAU][TAILLE_PLATEAU],
               int ligne_depart, int colonne_depart,
               int ligne_arrivee, int colonne_arrivee,
               int couleur_adversaire)
{
    if (couleur_adversaire != BLANC && couleur_adversaire != NOIR)
        return 0;
    if (couleur_adversaire == BLANC && estNoir(plateau[ligne_depart][colonne_depart]))
    {
        if (((ligne_arrivee == ligne_depart + 1 &&
              abs(colonne_arrivee - colonne_depart) == 1) &&
             plateau[ligne_depart][colonne_depart] == 'p') ||
            mouvement_Tour(plateau, ligne_depart, colonne_depart, ligne_arrivee, colonne_arrivee) ||
            mouvement_Fou(plateau, ligne_depart, colonne_depart, ligne_arrivee, colonne_arrivee) ||
            mouvement_Cavalier(plateau, ligne_depart, colonne_depart, ligne_arrivee, colonne_arrivee) ||
            mouvement_Dame(plateau, ligne_depart, colonne_depart, ligne_arrivee, colonne_arrivee) ||
            mouvement_Roi(plateau, ligne_depart, colonne_depart, ligne_arrivee, colonne_arrivee))
        {

            return NOIR;
        }
    }
    else if (couleur_adversaire == NOIR && estBlanc(plateau[ligne_depart][colonne_depart]))
    {
        if (((ligne_arrivee == ligne_depart - 1 &&
              abs(colonne_arrivee - colonne_depart) == 1) &&
             plateau[ligne_depart][colonne_depart] == 'P') ||
            mouvement_Tour(plateau, ligne_depart, colonne_depart, ligne_arrivee, colonne_arrivee) ||
            mouvement_Fou(plateau, ligne_depart, colonne_depart, ligne_arrivee, colonne_arrivee) ||
            mouvement_Cavalier(plateau, ligne_depart, colonne_depart, ligne_arrivee, colonne_arrivee) ||
            mouvement_Dame(plateau, ligne_depart, colonne_depart, ligne_arrivee, colonne_arrivee) ||
            mouvement_Roi(plateau, ligne_depart, colonne_depart, ligne_arrivee, colonne_arrivee))
        {

            return BLANC;
        }
    }
    return 0;
}

int check(Jeu *partie, int couleur)
{
    int ligne_roi = -1, colonne_roi = -1;
    if (partie == NULL || (couleur != BLANC && couleur != NOIR))
        return 0;
    char roi = (couleur == BLANC) ? 'K' : 'k';
    for (int i = 0; i < TAILLE_PLATEAU; i++)
    {
        for (int j = 0; j < TAILLE_PLATEAU; j++)
        {
            if (partie->plateau[i][j] == roi)
            {
                ligne_roi = i;
                colonne_roi = j;
                break;
            }
        }
        if (ligne_roi != -1)
            break;
    }
    if (ligne_roi == -1)
        return 0;
    for (int i = 0; i < TAILLE_PLATEAU; i++)
    {
        for (int j = 0; j < TAILLE_PLATEAU; j++)
        {
            if (estAttaque(partie->plateau, i, j, ligne_roi, colonne_roi, couleur) != 0)
            {
                return 1;
            }
        }
    }
    return 0;
}

int mouvementSecurise(Jeu *partie,
                      int ligne_depart, int colonne_depart,
                      int ligne_arrivee, int colonne_arrivee)
{
    if (!estInclu(ligne_depart, colonne_depart, ligne_arrivee, colonne_arrivee))
        return 0;
    char piece = partie->plateau[ligne_depart][colonne_depart];
    char destination = partie->plateau[ligne_arrivee][colonne_arrivee];
    if (destination == 'K' || destination == 'k')
        return 0;
    int couleur = partie->couleur_actuelle;
    int mouvement_valide = 0;
    if (partie->couleur_actuelle == BLANC && !estBlanc(piece))
        return 0;
    if (partie->couleur_actuelle == NOIR && !estNoir(piece))
        return 0;
    switch (piece)
    {
    case 'P':
    case 'p':
        mouvement_valide = mouvement_Pion(partie->plateau, ligne_depart, colonne_depart, ligne_arrivee, colonne_arrivee, partie);
        break;
    case 'R':
    case 'r':
        mouvement_valide = mouvement_Tour(partie->plateau, ligne_depart, colonne_depart, ligne_arrivee, colonne_arrivee);
        break;
    case 'B':
    case 'b':
        mouvement_valide = mouvement_Fou(partie->plateau, ligne_depart, colonne_depart, ligne_arrivee, colonne_arrivee);
        break;
    case 'N':
    case 'n':
        mouvement_valide = mouvement_Cavalier(partie->plateau, ligne_depart, colonne_depart, ligne_arrivee, colonne_arrivee);
        break;
    case 'Q':
    case 'q':
        mouvement_valide = mouvement_Dame(partie->plateau, ligne_depart, colonne_depart, ligne_arrivee, colonne_arrivee);
        break;
    case 'K':
    case 'k':
        mouvement_valide = mouvement_Roi(partie->plateau, ligne_depart, colonne_depart, ligne_arrivee, colonne_arrivee);
        break;
    default:
        return 0;
    }
    if (!mouvement_valide)
        return 0;
    int prise_en_passant = 0;
    char pion_capture = CASE_VIDE;
    if ((piece == 'P' || piece == 'p') &&
        destination == CASE_VIDE &&
        colonne_depart != colonne_arrivee &&
        partie->priseEnPassantPossible &&
        partie->positionPionEnPassant.ligne == ligne_depart &&
        partie->positionPionEnPassant.colonne == colonne_arrivee)
    {
        pion_capture = partie->plateau[ligne_depart][colonne_arrivee];
        if ((piece == 'P' && pion_capture == 'p') ||
            (piece == 'p' && pion_capture == 'P'))
        {
            prise_en_passant = 1;
            partie->plateau[ligne_depart][colonne_arrivee] = CASE_VIDE;
        }
    }
    partie->plateau[ligne_arrivee][colonne_arrivee] = piece;
    partie->plateau[ligne_depart][colonne_depart] = CASE_VIDE;
    int enEchec = check(partie, couleur);
    partie->plateau[ligne_depart][colonne_depart] = piece;
    partie->plateau[ligne_arrivee][colonne_arrivee] = destination;
    if (prise_en_passant)
    {
        partie->plateau[ligne_depart][colonne_arrivee] = pion_capture;
    }
    return !enEchec;
}

int echecEtMat(Jeu *partie, int couleur)
{
    int i, j, z, w;
    if (couleur != BLANC && couleur != NOIR)
        return 0;
    if (check(partie, couleur))
    {
        for (i = 0; i < TAILLE_PLATEAU; i++)
        {
            for (j = 0; j < TAILLE_PLATEAU; j++)
            {
                if (couleur == BLANC && !estBlanc(partie->plateau[i][j]))
                    continue;
                if (couleur == NOIR && !estNoir(partie->plateau[i][j]))
                    continue;
                for (z = 0; z < TAILLE_PLATEAU; z++)
                {
                    for (w = 0; w < TAILLE_PLATEAU; w++)
                    {
                        if (mouvementSecurise(partie, i, j, z, w))
                        {
                            return 0;
                        }
                    }
                }
            }
        }
        return 1;
    }
    else
    {
        return 0;
    }
}

int pat(Jeu *partie, int couleur)
{
    int i, j, z, w;
    if (couleur != BLANC && couleur != NOIR)
        return 0;
    if (couleur != partie->couleur_actuelle)
        return 0;
    if (check(partie, couleur))
    {
        return 0;
    }
    else
    {
        for (i = 0; i < TAILLE_PLATEAU; i++)
        {
            for (j = 0; j < TAILLE_PLATEAU; j++)
            {
                if (couleur == BLANC && !estBlanc(partie->plateau[i][j]))
                    continue;
                if (couleur == NOIR && !estNoir(partie->plateau[i][j]))
                    continue;
                for (z = 0; z < TAILLE_PLATEAU; z++)
                {
                    for (w = 0; w < TAILLE_PLATEAU; w++)
                    {
                        if (mouvementSecurise(partie, i, j, z, w))
                        {
                            return 0;
                        }
                    }
                }
            }
        }
        return 1;
    }
}

int materielInsuffisant(Jeu *partie, Compteur *compte)
{
    scanner(partie, compte);
    if (compte->comptDame_Noir == 0 &&
        compte->comptTour_Noir == 0 &&
        compte->comptPion_Noir == 0 &&
        compte->comptDame_Blanc == 0 &&
        compte->comptTour_Blanc == 0 &&
        compte->comptPion_Blanc == 0)
    {
        if (compte->comptFou_Noir == 0 &&
            compte->comptCavalier_Noir == 0 &&
            compte->comptFou_Blanc == 0 &&
            compte->comptCavalier_Blanc == 0)
            return 1;
        if (((compte->comptFou_Noir == 1 &&
              compte->comptFou_Blanc == 0) ||
             (compte->comptFou_Noir == 0 &&
              compte->comptFou_Blanc == 1)) &&
            compte->comptCavalier_Noir == 0 &&
            compte->comptCavalier_Blanc == 0)
            return 1;
        if (((compte->comptCavalier_Blanc == 1 &&
              compte->comptCavalier_Noir == 0) ||
             (compte->comptCavalier_Blanc == 0 &&
              compte->comptCavalier_Noir == 1)) &&
            compte->comptFou_Blanc == 0 &&
            compte->comptFou_Noir == 0)
            return 1;
        if (compte->comptFou_Noir == 1 &&
            compte->comptFou_Blanc == 1 &&
            (compte->fouNoir_pst.ligne + compte->fouNoir_pst.colonne) % 2 == (compte->fouBlanc_pst.ligne + compte->fouBlanc_pst.colonne) % 2 &&
            compte->comptCavalier_Noir == 0 &&
            compte->comptCavalier_Blanc == 0)
            return 1;
    }
    return 0;
}
int peutRoquer(Jeu *partie, int cote)
{
    int i, j, z;
    if (cote != ROI && cote != DAME)
        return 0;
    if (partie->couleur_actuelle != BLANC &&
        partie->couleur_actuelle != NOIR)
    {
        return 0;
    }
    if (partie->couleur_actuelle == BLANC &&
        partie->deplaceRoi_blanc != 0)
    {
        return 0;
    }
    else if (partie->couleur_actuelle == NOIR &&
             partie->deplaceRoi_noir != 0)
    {
        return 0;
    }
    if (cote == ROI)
    {
        if (partie->couleur_actuelle == BLANC)
        {
            if (partie->deplaceTour_blancRoi != 0)
            {
                return 0;
            }
            if (partie->plateau[7][7] != 'R')
            {
                return 0;
            }
            for (i = 6; i > 4; i--)
            {
                if (partie->plateau[7][i] != CASE_VIDE)
                {
                    return 0;
                }
            }
            for (i = 6; i > 3; i--)
            {
                for (j = 0; j < TAILLE_PLATEAU; j++)
                {
                    for (z = 0; z < TAILLE_PLATEAU; z++)
                    {
                        if (estAttaque(partie->plateau, j, z, 7, i, BLANC) == NOIR)
                        {
                            return 0;
                        }
                    }
                }
            }
        }
        else if (partie->couleur_actuelle == NOIR)
        {
            if (partie->deplaceTour_noirRoi != 0)
            {
                return 0;
            }

            if (partie->plateau[0][7] != 'r')
            {
                return 0;
            }
            for (i = 6; i > 4; i--)
            {
                if (partie->plateau[0][i] != CASE_VIDE)
                {
                    return 0;
                }
            }
            for (i = 6; i > 3; i--)
            {
                for (j = 0; j < TAILLE_PLATEAU; j++)
                {
                    for (z = 0; z < TAILLE_PLATEAU; z++)
                    {
                        if (estAttaque(partie->plateau, j, z, 0, i, NOIR) == BLANC)
                        {
                            return 0;
                        }
                    }
                }
            }
        }
    }
    else if (cote == DAME)
    {
        if (partie->couleur_actuelle == BLANC)
        {
            if (partie->deplaceTour_blancDame != 0)
            {
                return 0;
            }
            if (partie->plateau[7][0] != 'R')
            {
                return 0;
            }
            for (i = 1; i < 4; i++)
            {
                if (partie->plateau[7][i] != CASE_VIDE)
                {
                    return 0;
                }
            }
            for (i = 2; i < 5; i++)
            {
                for (j = 0; j < TAILLE_PLATEAU; j++)
                {
                    for (z = 0; z < TAILLE_PLATEAU; z++)
                    {
                        if (estAttaque(partie->plateau, j, z, 7, i, BLANC) == NOIR)
                        {
                            return 0;
                        }
                    }
                }
            }
        }
        else if (partie->couleur_actuelle == NOIR)
        {
            if (partie->deplaceTour_noirDame != 0)
            {
                return 0;
            }
            if (partie->plateau[0][0] != 'r')
            {
                return 0;
            }
            for (i = 1; i < 4; i++)
            {
                if (partie->plateau[0][i] != CASE_VIDE)
                {
                    return 0;
                }
            }
            for (i = 2; i < 5; i++)
            {
                for (j = 0; j < TAILLE_PLATEAU; j++)
                {
                    for (z = 0; z < TAILLE_PLATEAU; z++)
                    {
                        if (estAttaque(partie->plateau, j, z, 0, i, NOIR) == BLANC)
                        {
                            return 0;
                        }
                    }
                }
            }
        }
    }
    if (check(partie, partie->couleur_actuelle))
    {
        return 0;
    }
    return 1;
}

void effectuerRoque(Jeu *partie, int cote)
{
    if (peutRoquer(partie, cote))
    {
        if (cote == ROI)
        {
            if (partie->couleur_actuelle == BLANC)
            {
                partie->plateau[7][4] = CASE_VIDE;
                partie->plateau[7][6] = 'K';
                partie->plateau[7][7] = CASE_VIDE;
                partie->plateau[7][5] = 'R';
                partie->deplaceRoi_blanc = 1;
                partie->deplaceTour_blancRoi = 1;
            }
            else if (partie->couleur_actuelle == NOIR)
            {
                partie->plateau[0][4] = CASE_VIDE;
                partie->plateau[0][6] = 'k';
                partie->plateau[0][7] = CASE_VIDE;
                partie->plateau[0][5] = 'r';
                partie->deplaceRoi_noir = 1;
                partie->deplaceTour_noirRoi = 1;
            }
        }
        else if (cote == DAME)
        {
            if (partie->couleur_actuelle == BLANC)
            {
                partie->plateau[7][4] = CASE_VIDE;
                partie->plateau[7][2] = 'K';
                partie->plateau[7][0] = CASE_VIDE;
                partie->plateau[7][3] = 'R';
                partie->deplaceRoi_blanc = 1;
                partie->deplaceTour_blancDame = 1;
            }
            else if (partie->couleur_actuelle == NOIR)
            {
                partie->plateau[0][4] = CASE_VIDE;
                partie->plateau[0][2] = 'k';
                partie->plateau[0][0] = CASE_VIDE;
                partie->plateau[0][3] = 'r';
                partie->deplaceRoi_noir = 1;
                partie->deplaceTour_noirDame = 1;
            }
        }
        partie->couleur_actuelle *= -1;
    }
}

int promouvoirPion(Jeu *partie, int ligne, int colonne, char choix)
{
    if ((ligne < 0 || ligne >= TAILLE_PLATEAU) ||
        (colonne < 0 || colonne >= TAILLE_PLATEAU))
        return 0;
    if (partie->promotionRequired == 0)
        return 0;
    if ((partie->plateau[ligne][colonne] != 'p' &&
         partie->plateau[ligne][colonne] != 'P') ||
        (ligne != 0 && ligne != 7))
        return 0;
    if ((choix != 'Q' && choix != 'q') &&
        (choix != 'N' && choix != 'n') &&
        (choix != 'B' && choix != 'b') &&
        (choix != 'R' && choix != 'r'))
        return 0;
    if ((partie->plateau[ligne][colonne] == 'p' && choix >= 'A' && choix <= 'Z') ||
        (partie->plateau[ligne][colonne] == 'P' && choix >= 'a' && choix <= 'z'))
        return 0;
    if ((partie->plateau[ligne][colonne] == 'p' && ligne != 7) ||
        (partie->plateau[ligne][colonne] == 'P' && ligne != 0))
        return 0;
    partie->plateau[ligne][colonne] = choix;
    partie->promotionRequired = 0;
    return 1;
}

void afficher_scores(Jeu *partie)
{
    printf("======= Scores =======\n   Blanc : %d points\n   Noir : %d point\n======================\n", partie->score_blanc, partie->score_noir);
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