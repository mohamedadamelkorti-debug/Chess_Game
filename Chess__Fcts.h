#ifndef CHESS__FCTS_H
#define CHESS__FCTS_H

#define TAILLE_PLATEAU 8
#define CASE_VIDE '.'
#define BLANC 1
#define NOIR -1
#define ROI 2
#define DAME -2

/* Etape 1 : Structures */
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
    int score_blanc, score_noir;
} Jeu;

/* Etape 2 : Initialisation et Affichage */
void initialiser_plateau(char plateau[TAILLE_PLATEAU][TAILLE_PLATEAU]);
void afficher_plateau(char plateau[TAILLE_PLATEAU][TAILLE_PLATEAU]);
void intialisation_jeu(Jeu *partie);

/* Etape 3 : Ensemble des tests */
int estPiece(char piece);
int estBlanc(char piece);
int estNoir(char piece);
int estInclu(
    int ligne_depart,
    int colonne_depart,
    int ligne_arrivee,
    int colonne_arrivee);

/* Etape 4 : Ensemble des mouvements des pieces */
int mouvement_Pion(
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

/* Etape 5 : Mouvements speciaux*/
void capturementScore(Jeu *partie, char piece);
void afficher_scores(Jeu *partie);
int deplacement(Jeu *partie, int ligne_depart, int colonne_depart, int ligne_arrivee, int colonne_arrivee);
int estAttaque(char plateau[TAILLE_PLATEAU][TAILLE_PLATEAU],
               int ligne_depart, int colonne_depart, int ligne_arrivee, int colonne_arrivee, int couleur_adversaire);
int check(Jeu *partie, int couleur);
int mouvementSecurise(Jeu *partie,
                      int ligne_depart, int colonne_depart,
                      int ligne_arrivee, int colonne_arrivee);
int echecEtMat(Jeu *partie, int couleur);
int pat(Jeu *partie, int couleur);
int peutRoquer(Jeu *partie, int cote);
void effectuerRoque(Jeu *partie, int cote);

#endif