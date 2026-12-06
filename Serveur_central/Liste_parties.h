#pragma once
#include "partie_t.h"
#include "grammaire.h"

typedef struct Liste_parties {
    struct Partie partie;
    int num_partie;
    struct Liste_parties *partie_suivante;
    struct Liste_parties *partie_precedente;
} Liste_parties;