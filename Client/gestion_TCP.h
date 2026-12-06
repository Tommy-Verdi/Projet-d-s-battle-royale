#pragma once

#include <string.h>
#include <stdbool.h>
#include <netdb.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <stdio.h>
#include <ncurses.h>
#include "Requete.h"

bool connexion(int sockTCP, char adresse[15]);
bool identification(int sockTCP, char pseudo[25]);
bool envoi_res_des(int sockTCP, int sockUDP, int *res);
int get_score(int sockTCP, int sockUDP);
int liste_parties(int sockTCP, int sockUDP, char ***liste, int **nbJoueurs, int **ports);
void connexion_partie(int port, bool MJ, int socketMJ, int nbJoueurs);
void fin_partie(int sockTCP_partie, int sockUDP, char vainqueur[25], bool MJ);
void commencer_partie(int sockTCP);
void empoigneur_deconnexion(int sig);