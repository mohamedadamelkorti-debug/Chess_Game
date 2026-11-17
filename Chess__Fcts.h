#ifndef CHESS__FCTS_H
#define CHESS__FCTS_H

#define TAILLE_PLATEAU 8
#define CASE_VIDE '.'

void initialiser_plateau(char plateau[TAILLE_PLATEAU][TAILLE_PLATEAU]);
void afficher_plateau(char plateau[TAILLE_PLATEAU][TAILLE_PLATEAU]);

int estPiece(char piece);
int estBlanc(char piece);
int estNoir(char piece);

#endif