#pragma once
#include "grammaire.h"

enum requete_t
{
    FIN = 0,
    RES_LANCE_DES,
    CONNEXION,
    CONSULTER_SCORE,
    LISTE,
    RESEND,
    DUEL,
    MAJ,
    PARTIE
};
new class Requete
{
    // classe requete
    enum requete_t type_requete;
    size_t taille_requete;
} Requete;

enum requete_stats_t
{
    FIN_STATS = 0,
    LOGIN_USER,
    AFFICHER_SCORE,
    REGISTER_SCORE,
    TABLEAU_SCORE
};

new class Requete_stats
{
    // classe requete
    enum requete_stats_t type_requete;
    size_t taille_requete;
} Requete_stats;