#pragma once

typedef struct Partie{
    char nom[50];
    int nbJoueurs;
    char joueurs[4][25];
    int port;
} Partie;