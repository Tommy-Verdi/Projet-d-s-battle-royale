#include <ncurses.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include "Menu.h"

void menus_init(int sockTCP, int sockUDP); // Fonction qui initialise les menus

unsigned short menu_input(unsigned short curPos, unsigned short nChoix, int n_max); // Fonction qui gère les inputs dans le menu

void afficher_menu(int numMenu, short unsigned curPos); // Fonction qui affiche le menu

// Fonctions de la CLASSE menu 
void afficher_joueurs(int sockTCP, int sockUDP, int menuPrecedent);

void afficher_score(int sockTCP, int sockUDP, int menuPrecedent);

void retour(int sockTCP, int sockUDP, int menuPrecedent);

void changerMenu(short numMenu);

void creer_partie(int sockTCP, int sockUDP, int menuPrecedent);

void ajouter_joueur(int sockTCP, int sockUDP, int menuPrecedent);

void lancer_jeu(int sockTCP, int sockUDP, int menuPrecedent); 

void rejoindre_partie(int sockTCP, int sockUDP, int menuPrecedent);

void jet_des(int sockTCP, int sockUDP, int pv);