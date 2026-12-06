#include "grammaire.h"
#include <stdlib.h>

enum type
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

new class
{
    // classe requete
    enum type type;
    size_t taille;
} Requete;