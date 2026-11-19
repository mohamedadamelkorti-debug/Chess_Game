#ifndef CHESS__FCTS_H
#define CHESS__FCTS_H

#define TAILLE_PLATEAU 8
#define CASE_VIDE '.'

/* Etape 1 : Intialisation et Affichage */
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

#endif