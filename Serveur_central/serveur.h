#pragma once

#include "Utilisateur.h"
#include "Liste_parties.h"
#include "Requete.h"
#include <signal.h>
#include <stdbool.h>
#include <string.h>
#include <netinet/in.h>
#include <unistd.h>
#include <arpa/inet.h>

extern struct Liste_parties *parties;
extern Utilisateur *onlineUsers;
extern int *nbParties;
extern int *nbJoueurs;

void gererClient(int sockTCP, int sockUDP, Utilisateur *user, int port);

bool identification(int sockTCP, Utilisateur *user, Requete req);

void chargerUtilisateur(Utilisateur *user);

void envoyer_liste_parties(int sockTCP);

