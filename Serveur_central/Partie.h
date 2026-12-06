#pragma once
#include <time.h>
#include <arpa/inet.h>
#include "Utilisateur.h"
#include "create_socket.h"
#include "Liste_parties.h"
#include "requetes_stats.h"


#define PV_DEFAULT 30

void creer_partie(int sockMJ, Utilisateur mj, struct Partie *partie, char *multicast);

void Partie_en_cours(Utilisateur users[4], struct Partie partie, char *multicast);

void resultat_round(Utilisateur *joueur1, Utilisateur *joueur2);

void joueurs_init(Utilisateur users[4]);

short check_pv(Utilisateur users[4], int pool);

void reception_jet_des(int sockTCP, int jet[3], struct Partie);

void empoigneur_deconnexion(struct Partie partie);