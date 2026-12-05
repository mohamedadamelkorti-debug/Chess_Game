#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "raylib.h"
#include "Chess__Fcts.h"

static int selectionActive = 0;
static Position positionSelection;
static char choixPromotion = '\0';

Texture2D roi_blanc;
Texture2D dame_blanche;
Texture2D tour_blanche;
Texture2D fou_blanc;
Texture2D cavalier_blanc;
Texture2D pion_blanc;

Texture2D roi_noir;
Texture2D dame_noire;
Texture2D tour_noire;
Texture2D fou_noir;
Texture2D cavalier_noir;
Texture2D pion_noir;

int recevoir_deplacement(Position *positionDebut,
                         Position *positionArrivee)
{
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        return EN_ATTENTE;

    Vector2 souris = GetMousePosition();

    int colonne = (souris.x - 80) / 80;
    int ligne = (souris.y - 90) / 80;

    if (souris.x < 80 || souris.x >= 720 ||
        souris.y < 90 || souris.y >= 730)
        return EN_ATTENTE;

    if (!selectionActive)
    {
        positionSelection.ligne = ligne;
        positionSelection.colonne = colonne;
        selectionActive = 1;
    }
    else
    {
        *positionDebut = positionSelection;
        positionArrivee->ligne = ligne;
        positionArrivee->colonne = colonne;

        selectionActive = 0;
        return 1;
    }

    return EN_ATTENTE;
}

char recevoir_promotion(Jeu *partie)
{
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        return '\0';
    Vector2 souris = GetMousePosition();
    int colonne = (souris.x - DEPART_CHOIX_X) / TAILLE_CHOIX;
    if (souris.x < DEPART_CHOIX_X ||
        souris.x >= DEPART_CHOIX_X + 4 * TAILLE_CHOIX ||
        souris.y < DEPART_CHOIX_Y ||
        souris.y >= DEPART_CHOIX_Y + TAILLE_CHOIX)
        return '\0';
    if (colonne >= 0 && colonne < 4)
    {
        char piecesPromotion[4] = {'Q', 'R', 'B', 'N'};
        choixPromotion = piecesPromotion[colonne];
        char pion = partie->plateau[partie->positionPromotion.ligne]
                                   [partie->positionPromotion.colonne];
        if (estNoir(pion))
            choixPromotion += 32;
        return choixPromotion;
    }
    return '\0';
}

Texture2D obtenirTexturePiece(char piece)
{
    switch (piece)
    {
    case 'K':
        return roi_blanc;
    case 'Q':
        return dame_blanche;
    case 'R':
        return tour_blanche;
    case 'B':
        return fou_blanc;
    case 'N':
        return cavalier_blanc;
    case 'P':
        return pion_blanc;
    case 'k':
        return roi_noir;
    case 'q':
        return dame_noire;
    case 'r':
        return tour_noire;
    case 'b':
        return fou_noir;
    case 'n':
        return cavalier_noir;
    case 'p':
        return pion_noir;
    default:
        return (Texture2D){0};
    }
}

int main(void)
{
    InitWindow(800, 820, "Chess Game");

    roi_blanc = LoadTexture("Assets/png/white_king.png");
    dame_blanche = LoadTexture("Assets/png/white_queen.png");
    tour_blanche = LoadTexture("Assets/png/white_rook.png");
    fou_blanc = LoadTexture("Assets/png/white_bishop.png");
    cavalier_blanc = LoadTexture("Assets/png/white_knight.png");
    pion_blanc = LoadTexture("Assets/png/white_pawn.png");
    roi_noir = LoadTexture("Assets/png/black_king.png");
    dame_noire = LoadTexture("Assets/png/black_queen.png");
    tour_noire = LoadTexture("Assets/png/black_rook.png");
    fou_noir = LoadTexture("Assets/png/black_bishop.png");
    cavalier_noir = LoadTexture("Assets/png/black_knight.png");
    pion_noir = LoadTexture("Assets/png/black_pawn.png");

    Jeu *partie = malloc(sizeof(Jeu));
    if (partie == NULL)
    {
        fprintf(stderr, "Erreur d'allocation memoire.\n");
        return 1;
    }

    Compteur *compte = malloc(sizeof(Compteur));
    if (compte == NULL)
    {
        fprintf(stderr, "Erreur d'allocation memoire.\n");
        free(partie);
        return 1;
    }

    Position roiBlanc, roiNoir;
    int roiBlancEnEchec = 0;
    int roiNoirEnEchec = 0;

    initialiser_jeu(partie);

    Color couleur_claire = {240, 217, 181, 255};
    Color couleur_foncee = {181, 136, 99, 255};

    int resultat = EN_ATTENTE;
    int partieTerminee = 0;

    enum
    {
        MENU_PRINCIPAL,
        PARTIE_EN_COURS,
        MENU_FIN_PARTIE,
        PAUSE_MENU
    };

    int ecranActuel = MENU_PRINCIPAL;

    while (!WindowShouldClose())
    {
        BeginDrawing();
        if (ecranActuel == MENU_PRINCIPAL)
        {
            ClearBackground((Color){25, 28, 35, 255});

            const char *titre = "CHESS GAME";
            int largeurTitre = MeasureText(titre, 60);

            DrawText(titre, (800 - largeurTitre) / 2, 180, 60, RAYWHITE);

            Rectangle boutonJouer = {300, 350, 200, 60};
            Rectangle boutonQuitter = {300, 440, 200, 60};

            Vector2 souris = GetMousePosition();

            Color couleurJouer = CheckCollisionPointRec(souris, boutonJouer) ? GRAY : DARKGRAY;
            Color couleurQuitter = CheckCollisionPointRec(souris, boutonQuitter) ? GRAY : DARKGRAY;

            DrawRectangleRec(boutonJouer, couleurJouer);
            DrawRectangleRec(boutonQuitter, couleurQuitter);

            DrawText("PLAY",
                     (int)(boutonJouer.x + (boutonJouer.width - MeasureText("PLAY", 30)) / 2),
                     (int)(boutonJouer.y + (boutonJouer.height - 30) / 2),
                     30, RAYWHITE);

            DrawText("QUIT",
                     (int)(boutonQuitter.x + (boutonQuitter.width - MeasureText("QUIT", 30)) / 2),
                     (int)(boutonQuitter.y + (boutonQuitter.height - 30) / 2),
                     30, RAYWHITE);

            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                if (CheckCollisionPointRec(souris, boutonJouer))
                {
                    initialiser_jeu(partie);
                    selectionActive = 0;
                    resultat = EN_ATTENTE;
                    partieTerminee = 0;
                    ecranActuel = PARTIE_EN_COURS;
                }
                else if (CheckCollisionPointRec(souris, boutonQuitter))
                {
                    EndDrawing();
                    break;
                }
            }
        }
        else if (ecranActuel == PARTIE_EN_COURS)
        {
            Rectangle boutonPause = {740, 5, 40, 40};
            DrawRectangleRec(boutonPause, DARKGRAY);
            DrawRectangle(752, 15, 5, 20, RAYWHITE);
            DrawRectangle(764, 15, 5, 20, RAYWHITE);
            Vector2 souris = GetMousePosition();

            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
                CheckCollisionPointRec(souris, boutonPause))
            {
                ecranActuel = PAUSE_MENU;
            }

            if (ecranActuel == PARTIE_EN_COURS && !partieTerminee)
            {
                resultat = lancer_partie(partie, compte);
                if (resultat == QUITTER)
                {
                    EndDrawing();
                    break;
                }
                if (resultat == BLANC || resultat == NOIR || resultat == NULLE)
                {
                    partieTerminee = 1;
                    ecranActuel = MENU_FIN_PARTIE;
                }
            }

            ClearBackground((Color){218, 210, 195, 255});

            roiBlancEnEchec = check(partie, BLANC);
            roiNoirEnEchec = check(partie, NOIR);

            int offsetX = 80, offsetY = 90;
            const char *lettres = "ABCDEFGH";

            for (int colonne = 0; colonne < TAILLE_PLATEAU; colonne++)
            {
                int x = colonne * 80 + offsetX + 32;
                DrawText(TextFormat("%c", lettres[colonne]), x, offsetY - 25, 20, BLACK);
            }

            for (int colonne = 0; colonne < TAILLE_PLATEAU; colonne++)
            {
                int x = colonne * 80 + offsetX + 32;
                DrawText(TextFormat("%c", lettres[colonne]), x, offsetY + 640 + 5, 20, BLACK);
            }

            for (int ligne = 0; ligne < TAILLE_PLATEAU; ligne++)
            {
                int y = ligne * 80 + offsetY + 30;
                DrawText(TextFormat("%d", TAILLE_PLATEAU - ligne), offsetX - 25, y, 20, BLACK);
            }

            for (int ligne = 0; ligne < TAILLE_PLATEAU; ligne++)
            {
                int y = ligne * 80 + offsetY + 30;
                DrawText(TextFormat("%d", TAILLE_PLATEAU - ligne), offsetX + 640 + 10, y, 20, BLACK);
            }

            DrawRectangle(80, 5, 640, 45, (Color){120, 85, 55, 255});
            DrawText("BLACK", 100, 17, 22, RAYWHITE);
            DrawText(TextFormat("SCORE: %d", partie->score_noir), 570, 17, 22, RAYWHITE);
            for (int ligne = 0; ligne < TAILLE_PLATEAU; ligne++)
            {
                for (int colonne = 0; colonne < TAILLE_PLATEAU; colonne++)
                {
                    int x = colonne * 80 + offsetX, y = ligne * 80 + offsetY;
                    if ((ligne + colonne) % 2 == 0)
                    {
                        DrawRectangle(x, y, 80, 80, couleur_foncee);
                    }
                    else
                    {
                        DrawRectangle(x, y, 80, 80, couleur_claire);
                    }
                    if (selectionActive &&
                        positionSelection.ligne == ligne &&
                        positionSelection.colonne == colonne)
                    {
                        DrawRectangleLinesEx((Rectangle){x, y, 80, 80}, 3.0f, RED);
                    }
                    char piece = partie->plateau[ligne][colonne];
                    if (piece != CASE_VIDE)
                    {
                        Texture2D texture = obtenirTexturePiece(piece);
                        Rectangle source = {0, 0, (float)texture.width, (float)texture.height};
                        float echelle = 70.0f / fmaxf(texture.width, texture.height);
                        float largeur = texture.width * echelle;
                        float hauteur = texture.height * echelle;
                        Rectangle destination = {x + (80.0f - largeur) / 2.0f, y + (80.0f - hauteur) / 2.0f, largeur, hauteur};
                        DrawTexturePro(texture, source, destination, (Vector2){0, 0}, 0.0f, WHITE);
                        if ((piece == 'K' && roiBlancEnEchec) ||
                            (piece == 'k' && roiNoirEnEchec))
                        {
                            DrawRectangleLinesEx((Rectangle){x, y, 80, 80}, 4.0f, RED);
                        }
                    }
                }
            }

            for (int ligne = 0; ligne < TAILLE_PLATEAU; ligne++)
            {
                for (int colonne = 0; colonne < TAILLE_PLATEAU; colonne++)
                {
                    char piece = partie->plateau[ligne][colonne];
                    if (piece == 'K')
                    {
                        roiBlanc.ligne = ligne;
                        roiBlanc.colonne = colonne;
                    }
                    else if (piece == 'k')
                    {
                        roiNoir.ligne = ligne;
                        roiNoir.colonne = colonne;
                    }
                }
            }

            if (selectionActive)
            {
                char pieceSelectionne = partie->plateau[positionSelection.ligne][positionSelection.colonne];
                if ((partie->couleur_actuelle == BLANC && estBlanc(pieceSelectionne)) ||
                    (partie->couleur_actuelle == NOIR && estNoir(pieceSelectionne)))
                {
                    for (int ligneDestination = 0; ligneDestination < TAILLE_PLATEAU; ligneDestination++)
                    {
                        for (int colonneDestination = 0; colonneDestination < TAILLE_PLATEAU; colonneDestination++)
                        {
                            if (mouvementSecurise(partie, positionSelection.ligne, positionSelection.colonne, ligneDestination, colonneDestination))
                            {
                                char pieceDestination = partie->plateau[ligneDestination][colonneDestination];
                                int xDestination = offsetX + colonneDestination * 80;
                                int yDestination = offsetY + ligneDestination * 80;

                                int estPriseEnPassant = 0;
                                if (partie->priseEnPassantPossible &&
                                    (partie->plateau[positionSelection.ligne][positionSelection.colonne] == 'P' ||
                                     partie->plateau[positionSelection.ligne][positionSelection.colonne] == 'p') &&
                                    partie->positionPionEnPassant.ligne == positionSelection.ligne &&
                                    partie->positionPionEnPassant.colonne == colonneDestination)
                                {
                                    estPriseEnPassant = 1;
                                }

                                if (pieceDestination == CASE_VIDE && !estPriseEnPassant)
                                {
                                    DrawCircle(xDestination + 40, yDestination + 40, 9, (Color){80, 80, 80, 120});
                                }
                                else
                                {
                                    DrawCircleLines(xDestination + 40, yDestination + 40, 34, (Color){80, 80, 80, 180});
                                }
                            }
                        }
                    }
                }

                Color couleurRoque = {70, 70, 70, 220};
                Rectangle sourceRoi = {0, 0, (float)roi_blanc.width, (float)roi_blanc.height};
                Rectangle sourceTour = {0, 0, (float)tour_blanche.width, (float)tour_blanche.height};

                if (peutRoquer(partie, ROI))
                {
                    int x = offsetX + 6 * 80 + 18;
                    int y = offsetY + positionSelection.ligne * 80 + 28;
                    DrawTexturePro(roi_blanc, sourceRoi,
                                   (Rectangle){x, y, 20, 24},
                                   (Vector2){0, 0}, 0, couleurRoque);
                    DrawTexturePro(tour_blanche, sourceTour,
                                   (Rectangle){x + 24, y, 20, 24},
                                   (Vector2){0, 0}, 0, couleurRoque);
                }

                if (peutRoquer(partie, DAME))
                {
                    int x = offsetX + 2 * 80 + 18;
                    int y = offsetY + positionSelection.ligne * 80 + 28;
                    DrawTexturePro(roi_blanc, sourceRoi,
                                   (Rectangle){x, y, 20, 24},
                                   (Vector2){0, 0}, 0, couleurRoque);
                    DrawTexturePro(tour_blanche, sourceTour,
                                   (Rectangle){x + 24, y, 20, 24},
                                   (Vector2){0, 0}, 0, couleurRoque);
                }
            }

            DrawRectangle(80, 765, 640, 45, (Color){120, 85, 55, 255});
            DrawText("WHITE", 100, 777, 22, RAYWHITE);
            DrawText(TextFormat("SCORE: %d", partie->score_blanc), 570, 777, 22, RAYWHITE);

            if (partie->promotionEnCours)
            {
                char piecesPromotion[] = {'Q', 'R', 'B', 'N'};

                char pion = partie->plateau[partie->positionPromotion.ligne][partie->positionPromotion.colonne];
                if (estNoir(pion))
                {
                    for (int i = 0; i < 4; i++)
                    {
                        piecesPromotion[i] += 32;
                    }
                }

                for (int i = 0; i < 4; i++)
                {
                    int x = DEPART_CHOIX_X + i * TAILLE_CHOIX;

                    DrawRectangle(x, DEPART_CHOIX_Y, TAILLE_CHOIX, TAILLE_CHOIX, LIGHTGRAY);
                    DrawRectangleLines(x, DEPART_CHOIX_Y, TAILLE_CHOIX, TAILLE_CHOIX, BLACK);

                    Texture2D texture = obtenirTexturePiece(piecesPromotion[i]);

                    if (texture.width > 0 && texture.height > 0)
                    {
                        float echelle = 48.0f / (texture.width > texture.height ? texture.width : texture.height);

                        float largeur = texture.width * echelle;
                        float hauteur = texture.height * echelle;

                        Rectangle source = {0, 0, (float)texture.width, (float)texture.height};
                        Rectangle destination = {x + (TAILLE_CHOIX - largeur) / 2, DEPART_CHOIX_Y + (TAILLE_CHOIX - hauteur) / 2, largeur, hauteur};

                        DrawTexturePro(texture, source, destination,
                                       (Vector2){0, 0}, 0, WHITE);
                    }
                }
            }
        }
        else if (ecranActuel == PAUSE_MENU)
        {
            ClearBackground((Color){25, 28, 35, 255});

            DrawText("PAUSED", (800 - MeasureText("PAUSED", 40)) / 2, 210, 40, RAYWHITE);

            Rectangle boutonReprendre = {300, 288, 200, 50};
            Rectangle boutonRecommencer = {300, 353, 200, 50};
            Rectangle boutonMenu = {300, 418, 200, 50};
            Rectangle boutonQuitter = {300, 483, 200, 50};

            Vector2 souris = GetMousePosition();

            DrawRectangleRec(boutonReprendre, CheckCollisionPointRec(souris, boutonReprendre) ? GRAY : DARKGRAY);
            DrawText("RESUME",
                     (int)(boutonReprendre.x + (boutonReprendre.width - MeasureText("RESUME", 20)) / 2),
                     (int)(boutonReprendre.y + (boutonReprendre.height - 20) / 2),
                     20, RAYWHITE);

            DrawRectangleRec(boutonRecommencer, CheckCollisionPointRec(souris, boutonRecommencer) ? GRAY : DARKGRAY);
            DrawText("RESTART",
                     (int)(boutonRecommencer.x + (boutonRecommencer.width - MeasureText("RESTART", 20)) / 2),
                     (int)(boutonRecommencer.y + (boutonRecommencer.height - 20) / 2),
                     20, RAYWHITE);

            DrawRectangleRec(boutonMenu, CheckCollisionPointRec(souris, boutonMenu) ? GRAY : DARKGRAY);
            DrawText("MAIN MENU",
                     (int)(boutonMenu.x + (boutonMenu.width - MeasureText("MAIN MENU", 20)) / 2),
                     (int)(boutonMenu.y + (boutonMenu.height - 20) / 2),
                     20, RAYWHITE);

            DrawRectangleRec(boutonQuitter, CheckCollisionPointRec(souris, boutonQuitter) ? GRAY : DARKGRAY);
            DrawText("QUIT",
                     (int)(boutonQuitter.x + (boutonQuitter.width - MeasureText("QUIT", 20)) / 2),
                     (int)(boutonQuitter.y + (boutonQuitter.height - 20) / 2),
                     20, RAYWHITE);

            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                if (CheckCollisionPointRec(souris, boutonReprendre))
                {
                    ecranActuel = PARTIE_EN_COURS;
                }
                else if (CheckCollisionPointRec(souris, boutonRecommencer))
                {
                    initialiser_jeu(partie);
                    selectionActive = 0;
                    resultat = EN_ATTENTE;
                    partieTerminee = 0;
                    choixPromotion = '\0';
                    ecranActuel = PARTIE_EN_COURS;
                }
                else if (CheckCollisionPointRec(souris, boutonMenu))
                {
                    ecranActuel = MENU_PRINCIPAL;
                }
                else if (CheckCollisionPointRec(souris, boutonQuitter))
                {
                    EndDrawing();
                    break;
                }
            }
        }
        else if (ecranActuel == MENU_FIN_PARTIE)
        {
            ClearBackground((Color){25, 28, 35, 255});

            DrawRectangle(0, 0, 800, 820, (Color){0, 0, 0, 150});

            const char *message;
            if (resultat == BLANC)
                message = "WHITE WINS";
            else if (resultat == NOIR)
                message = "BLACK WINS";
            else
                message = "DRAW";

            const char *sousTitre = (resultat == NULLE) ? "GAME OVER" : "CHECKMATE";

            int largeurSousTitre = MeasureText(sousTitre, 25);
            int largeurTexte = MeasureText(message, 50);

            DrawText(sousTitre, (800 - largeurSousTitre) / 2, 250, 25, LIGHTGRAY);
            DrawText(message, (800 - largeurTexte) / 2, 300, 50, RAYWHITE);

            Rectangle boutonRestart = {300, 420, 200, 50};
            Rectangle boutonMenu = {300, 490, 200, 50};
            Rectangle boutonQuitter = {300, 560, 200, 50};

            Vector2 souris = GetMousePosition();

            DrawRectangleRec(boutonRestart, CheckCollisionPointRec(souris, boutonRestart) ? GRAY : DARKGRAY);
            DrawRectangleRec(boutonMenu, CheckCollisionPointRec(souris, boutonMenu) ? GRAY : DARKGRAY);
            DrawRectangleRec(boutonQuitter, CheckCollisionPointRec(souris, boutonQuitter) ? GRAY : DARKGRAY);

            DrawText("RESTART",
                     (int)(boutonRestart.x + (boutonRestart.width - MeasureText("RESTART", 25)) / 2),
                     (int)(boutonRestart.y + (boutonRestart.height - 25) / 2),
                     25, RAYWHITE);
            DrawText("MAIN MENU",
                     (int)(boutonMenu.x + (boutonMenu.width - MeasureText("MAIN MENU", 25)) / 2),
                     (int)(boutonMenu.y + (boutonMenu.height - 25) / 2),
                     25, RAYWHITE);
            DrawText("QUIT",
                     (int)(boutonQuitter.x + (boutonQuitter.width - MeasureText("QUIT", 25)) / 2),
                     (int)(boutonQuitter.y + (boutonQuitter.height - 25) / 2),
                     25, RAYWHITE);

            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                if (CheckCollisionPointRec(souris, boutonRestart))
                {
                    initialiser_jeu(partie);
                    selectionActive = 0;
                    resultat = EN_ATTENTE;
                    ecranActuel = PARTIE_EN_COURS;
                    partieTerminee = 0;
                }
                else if (CheckCollisionPointRec(souris, boutonMenu))
                {
                    ecranActuel = MENU_PRINCIPAL;
                }
                else if (CheckCollisionPointRec(souris, boutonQuitter))
                {
                    EndDrawing();
                    break;
                }
            }
        }

        EndDrawing();
    }

    UnloadTexture(roi_blanc);
    UnloadTexture(dame_blanche);
    UnloadTexture(tour_blanche);
    UnloadTexture(fou_blanc);
    UnloadTexture(cavalier_blanc);
    UnloadTexture(pion_blanc);
    UnloadTexture(roi_noir);
    UnloadTexture(dame_noire);
    UnloadTexture(tour_noire);
    UnloadTexture(fou_noir);
    UnloadTexture(cavalier_noir);
    UnloadTexture(pion_noir);

    CloseWindow();
    free(compte);
    free(partie);
    return 0;
}