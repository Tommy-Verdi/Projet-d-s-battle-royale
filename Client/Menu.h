#pragma once
#include "grammaire.h"

// Classe Menu
new class Menu {
    // Sockets nécessaires pour le passage de paramètres aux méthodes
    int sockUDP;
    int sockTCP;
    char message[300];
    char *choix[10];
    unsigned short nChoix;
    short menuPrecedent;
    void (**fonctions)(int, int, int);   // Contient les méthodes 
} menu_t;