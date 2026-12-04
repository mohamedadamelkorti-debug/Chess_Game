#ifndef CHESS__FCTS_H
#define CHESS__FCTS_H

#define TAILLE_PLATEAU 8
#define CASE_VIDE '.'
#define BLANC 1
#define NOIR -1
#define NULLE 0
#define ERREUR 9
#define QUITTER 13
#define EN_ATTENTE 14
#define ROI 2
#define DAME -2

#define TAILLE_CHOIX 60
#define DEPART_CHOIX_X 280
#define DEPART_CHOIX_Y 300

/* Etape 1 : Structures */
typedef struct
{
    int ligne;
    int colonne;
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
    int couleur_actuelle;
    int deplaceRoi_blanc;
    int deplaceRoi_noir;
    int deplaceTour_blancRoi;
    int deplaceTour_blancDame;
    int deplaceTour_noirRoi;
    int deplaceTour_noirDame;
    int score_blanc;
    int score_noir;
    int promotionRequired;
    int promotionEnCours;
    int priseEnPassantPossible;
    Position positionPionEnPassant;
    Position positionPromotion;
} Jeu;

typedef struct
{
    int comptDame_Noir, comptTour_Noir,
        comptFou_Noir, comptCavalier_Noir, comptPion_Noir;
    int comptDame_Blanc, comptTour_Blanc,
        comptFou_Blanc, comptCavalier_Blanc, comptPion_Blanc;
    Position fouBlanc_pst, fouNoir_pst;
} Compteur;

/* Etape 2 : Initialisation et affichage */
void initialiser_plateau(char plateau[TAILLE_PLATEAU][TAILLE_PLATEAU]);
void initialiser_jeu(Jeu *partie);
int lancer_partie(Jeu *partie, Compteur *compte);

/* Etape 3 : Tests */
int estPiece(char piece);
int estBlanc(char piece);
int estNoir(char piece);

int estInclu(
    int ligne_depart,
    int colonne_depart,
    int ligne_arrivee,
    int colonne_arrivee);

void scanner(Jeu *partie, Compteur *compte);

/* Etape 4 : Mouvements des pieces */
int mouvement_Pion(
    char plateau[TAILLE_PLATEAU][TAILLE_PLATEAU],
    int ligne_depart,
    int colonne_depart,
    int ligne_arrivee,
    int colonne_arrivee,
    Jeu *partie);

int mouvement_Tour(
    char plateau[TAILLE_PLATEAU][TAILLE_PLATEAU],
    int ligne_depart,
    int colonne_depart,
    int ligne_arrivee,
    int colonne_arrivee);

int mouvement_Fou(
    char plateau[TAILLE_PLATEAU][TAILLE_PLATEAU],
    int ligne_depart,
    int colonne_depart,
    int ligne_arrivee,
    int colonne_arrivee);

int mouvement_Cavalier(
    char plateau[TAILLE_PLATEAU][TAILLE_PLATEAU],
    int ligne_depart,
    int colonne_depart,
    int ligne_arrivee,
    int colonne_arrivee);

int mouvement_Dame(
    char plateau[TAILLE_PLATEAU][TAILLE_PLATEAU],
    int ligne_depart,
    int colonne_depart,
    int ligne_arrivee,
    int colonne_arrivee);

int mouvement_Roi(
    char plateau[TAILLE_PLATEAU][TAILLE_PLATEAU],
    int ligne_depart,
    int colonne_depart,
    int ligne_arrivee,
    int colonne_arrivee);

/* Etape 5 : Gestion des captures et des mouvements */
void capturementScore(Jeu *partie, char piece);

int deplacement(
    Jeu *partie,
    int ligne_depart,
    int colonne_depart,
    int ligne_arrivee,
    int colonne_arrivee);

int estAttaque(
    char plateau[TAILLE_PLATEAU][TAILLE_PLATEAU],
    int ligne_depart,
    int colonne_depart,
    int ligne_arrivee,
    int colonne_arrivee,
    int couleur_adversaire);

int check(Jeu *partie, int couleur);

int mouvementSecurise(
    Jeu *partie,
    int ligne_depart,
    int colonne_depart,
    int ligne_arrivee,
    int colonne_arrivee);

int echecEtMat(Jeu *partie, int couleur);
int pat(Jeu *partie, int couleur);
int materielInsuffisant(Jeu *partie, Compteur *compte);

int peutRoquer(Jeu *partie, int cote);
void effectuerRoque(Jeu *partie, int cote);

int promouvoirPion(Jeu *partie, int ligne, int colonne, char choix);

void afficher_scores(Jeu *partie);
void afficher_plateau(char plateau[TAILLE_PLATEAU][TAILLE_PLATEAU]);

/*Etape 6 : Gestion de l'interface graphique*/
int recevoir_deplacement(Position *positionDebut,
                         Position *positionArrivee);
char recevoir_promotion(Jeu *partie);

#endif