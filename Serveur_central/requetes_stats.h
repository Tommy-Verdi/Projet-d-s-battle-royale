#pragma once
#include "grammaire.h"
#include <stdbool.h>
#include "Requete.h"

new class tableau_score
{
    char username[25];
    int score;
    int nbvictoires;
    int nbdefaites;
    int size;
} tableau_score;

void gererServStats(Requete_stats req, char username[25], bool gagne, int *score[3], tableau_score *tab_score[]);