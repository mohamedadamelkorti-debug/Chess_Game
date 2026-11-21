#ifndef CHESS__FCTS_H
#define CHESS__FCTS_H

#define TAILLE_PLATEAU 8
#define CASE_VIDE '.'
#define BLANC 1
#define NOIR -1
#define ROI 2
#define DAME -2

/* Etape 1 : Initialisation et Affichage */
void initialiser_plateau(char plateau[TAILLE_PLATEAU][TAILLE_PLATEAU]);
void afficher_plateau(char plateau[TAILLE_PLATEAU][TAILLE_PLATEAU]);

/* Etape 2 : Ensemble des tests */
int estPiece(char piece);
int estBlanc(char piece);
int estNoir(char piece);
int estInclu(
    int ligne_depart,
    int colonne_depart,
    int ligne_arrivee,
    int colonne_arrivee);

/* Etape 3 : Ensemble des mouvements des pieces */
int mouvement_pion(
    char plateau[TAILLE_PLATEAU][TAILLE_PLATEAU],
    int ligne_depart,
    int colonne_depart,
    int ligne_arrivee,
    int colonne_arrivee);
int mouvement_Tour(char plateau[TAILLE_PLATEAU][TAILLE_PLATEAU], int ligne_depart, int colonne_depart, int ligne_arrivee, int colonne_arrivee);
int mouvement_Fou(char plateau[TAILLE_PLATEAU][TAILLE_PLATEAU], int ligne_depart, int colonne_depart, int ligne_arrivee, int colonne_arrivee);
int mouvement_Cavalier(char plateau[TAILLE_PLATEAU][TAILLE_PLATEAU], int ligne_depart, int colonne_depart, int ligne_arrivee, int colonne_arrivee);
int mouvement_Dame(char plateau[TAILLE_PLATEAU][TAILLE_PLATEAU], int ligne_depart, int colonne_depart, int ligne_arrivee, int colonne_arrivee);
int mouvement_Roi(char plateau[TAILLE_PLATEAU][TAILLE_PLATEAU], int ligne_depart, int colonne_depart, int ligne_arrivee, int colonne_arrivee);

/* Etape 4 : Structures */
typedef struct
{
    int ligne, colonne;
} Position;

typedef struct
{
    char type;
    int couleur;
    Position pst;
} Piece;

typedef struct
{
    char plateau[TAILLE_PLATEAU][TAILLE_PLATEAU];
    int couleur_actuelle,
        deplaceRoi_blanc,
        deplaceRoi_noir,
        deplaceTour_blancRoi,
        deplaceTour_blancDame,
        deplaceTour_noirRoi,
        deplaceTour_noirDame;
} Jeu;

/* Etape 5 : Mouvements speciaux*/
int peutRoquer(Jeu *partie, int cote);

#endif