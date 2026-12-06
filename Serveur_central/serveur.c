#include "create_socket.h"
#include "serveur.h"
#include "Partie.h"
#include <sys/mman.h>

#define USER_MAX 50

Utilisateur *onlineUsers;
//struct Partie *nouvelle_partie;
Liste_parties *debut_liste;
Liste_parties *parties;
int *nbParties;
int *nbJoueurs;
bool *numero_utilisateur;

int main(char argc, char *argv[])
{
    parties = mmap(NULL, sizeof(Liste_parties) * USER_MAX, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    debut_liste = mmap(NULL, sizeof(Liste_parties), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    //nouvelle_partie = mmap(NULL, sizeof(struct Partie) * USER_MAX, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    onlineUsers = mmap(NULL, sizeof(Utilisateur) * USER_MAX, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    nbParties = mmap(NULL, sizeof(int), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    nbJoueurs = mmap(NULL, sizeof(int), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0); 
    numero_utilisateur = mmap(NULL, USER_MAX, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0); 
        
    *nbJoueurs = 0;
    *nbParties = 0;
    Utilisateur user;
    int socket_ecoute, socket_serviceTCP, sockUDP;
    static struct sockaddr_in addr_client;
    int lg;
    if (argv[1] == NULL)
    {
        perror("Erreur: Port non specifie");
        exit(1);
    }
    int port = atoi(argv[1]);

    for (int i = 0; i < USER_MAX; i++) {
        //nouvelle_partie[i].port = port+i+1;
        numero_utilisateur[i] = true;
        parties[i].partie_precedente = NULL;
        parties[i].partie_suivante = NULL;
        parties[i].partie.port = port+i+1;
        parties[i].partie.nbJoueurs = 0;
    }
        debut_liste->partie_precedente = NULL;
        debut_liste->partie_suivante = NULL;

    socket_ecoute = creerSocketTCP(port);
    if (socket_ecoute == -1)
    {
        perror("creation socket service");
        exit(1);
    }
    if (listen(socket_ecoute, 10) == -1)
    {
        perror("erreur listen");
        exit(1);
    }
    sockUDP = creerSocketUDP(port);
    if (sockUDP == -1)
    {
        perror("creation socket UDP");
        exit(1);
    }
    signal(SIGCHLD, SIG_IGN);
    while (1)
    {
        lg = sizeof(struct sockaddr_in);
        fprintf(stderr, "En attente d'une nouvelle connexion...\n");
        socket_serviceTCP = accept(socket_ecoute, (struct sockaddr *)&addr_client, &lg);
        /*struct Partie *nouvelle_partie = mmap(NULL, sizeof(struct Partie), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
        Liste_parties *chainon = mmap(NULL, sizeof(Liste_parties), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);*/

        if (fork() == 0)
        {
            close(socket_ecoute);
            user.ip = inet_ntoa(addr_client.sin_addr);
            user.id = 0;

            while (!numero_utilisateur[user.id])
                user.id++;
            //onlineUsers[user.id] = user;
            numero_utilisateur[user.id] = false;
            (*nbJoueurs)++;

            fprintf(stderr, "Nouveau client : %s\n", user.ip);
            gererClient(socket_serviceTCP, sockUDP, &user, port);

            fprintf(stdout, "Déconnexion de %s\n", user.username);

            numero_utilisateur[user.id] = true;
            close(socket_serviceTCP);
            (*nbJoueurs)--;
            exit(0);
        }
        close(socket_serviceTCP);
    }
}

bool identification(int sockTCP, Utilisateur *user, Requete req) {
    char pseudo[25] = {0};
    int nb_octets = read(sockTCP, pseudo, req.taille_requete);

    if (nb_octets <= 0) {
        perror("Erreur lors de la réception du pseudo");
        return false;
    }
    strcpy(user->username, pseudo);
    
    printf("Connexion : %s\n", user->username);

    int confirmation = 1;

    if (write(sockTCP, &confirmation, sizeof(int)) <= 0) {
        perror("Erreur à l'envoie de la confirmation");
    }

    return true;
}

void chargerUtilisateur(Utilisateur *user) {
    printf("Connexion : %s", user->username);
    // Vérifier si le nom d'utilisateur est présent de la base de donnée
        // Si oui, on charge le score et l'id correspondant dans user
        //sinon on génère un nouvel ID et on met 0 dans le score
}

void gererClient(int sockTCP, int sockUDP, Utilisateur *user, int port)
{
    bool continuer = true;
    while (continuer) {
        int nb_octets;
        Requete req;
        fprintf(stdout, "En attente de requête ...\n");
        nb_octets = read(sockTCP, &req, sizeof(Requete));
        fprintf(stdout, "taille reçu = %ld\n requete type %d\n", req.taille_requete, req.type_requete); 
        if (nb_octets <= 0)
        {
            perror("reception données");
            continuer = false;
        }
        switch (req.type_requete)
        {
        case FIN:
            Requete_stats req_stats;
            req_stats.type_requete = FIN_STATS;
            gererServStats(req_stats, NULL, NULL, NULL, NULL);
            fprintf(stdout, "fin");
            continuer = false;
            break;
        case CONNEXION:
            fprintf(stdout, "Requête CONNEXION\n");
            if (!identification(sockTCP, user, req)) {
                perror("Erreur identification");
                continuer = false;
            }
            req_stats.type_requete = LOGIN_USER;
            gererServStats(req_stats, user->username, NULL, NULL, NULL);
            break;
        case CONSULTER_SCORE:
            // requete sur le serveur des stats en UDP -- Eventuellement regarder pour l'utilisation de java RMI
            req_stats.type_requete = TABLEAU_SCORE;
            tableau_score **tab_score;
            gererServStats(req_stats, NULL, NULL, NULL, tab_score);
            break;
        case LISTE:
            // Renvoie la liste des parties existantes
            fprintf(stdout, "Requête LISTE\n");
            char *poubelle = (char *)malloc(req.taille_requete * sizeof(char));
            if (read(sockTCP, &poubelle, req.taille_requete) <= 0) {
                perror("Erreur poubelle");
                continuer = false;
            }
            envoyer_liste_parties(sockTCP);
            break;
        case PARTIE:
            // Créer une nouvelle partie
            fprintf(stdout, "Requête PARTIE\n");
            char nomPartie[50];
            if (read(sockTCP, nomPartie, 50) <= 0) {
                perror("Erreur nom de partie");
                break;
            }

            strcpy(parties[user->id].partie.nom, nomPartie);
            
            fprintf(stdout, "Nom de la partie : %s\n", parties[user->id].partie.nom);

            parties[user->id].num_partie = (*nbParties);
            parties[user->id].partie_suivante = NULL;

            Liste_parties *liste = debut_liste;
            while(liste->partie_suivante != NULL) {
                liste = liste->partie_suivante;
            }

            parties[user->id].partie_precedente = liste;
            liste->partie_suivante = &parties[user->id];
            (*nbParties)++;

            creer_partie(sockTCP, *user, &parties[user->id].partie, "230.42.42.42");

            // Destruction partie

            parties[user->id].partie_precedente->partie_suivante = parties[user->id].partie_suivante;

            if (parties[user->id].partie_suivante != NULL) {
                parties[user->id].partie_suivante->partie_precedente = parties[user->id].partie_precedente;
            }

            parties[user->id].partie_precedente = NULL;
            parties[user->id].partie_suivante = NULL;

            bzero(parties[user->id].partie.nom, 50);
            bzero(parties[user->id].partie.joueurs, 25*4);
            parties[user->id].partie.nbJoueurs = 0;

            (*nbParties)--;

            break;
        default:
            continuer = false;
        }
    }
}

void envoyer_liste_parties(int sockTCP) {

    fprintf(stdout, "nbParties = %d\n", *nbParties);
    if (write(sockTCP, nbParties, sizeof(int)) <= 0) {
        perror("Erreur à l'envoie de nbParties");
    }

    Liste_parties *liste = debut_liste;
    while(*nbParties > 0 && liste->partie_suivante != NULL) {
        liste = liste->partie_suivante;
        fprintf(stdout, "Partie %d\n\t%s\n\t%s\n", liste->num_partie, liste->partie.nom, liste->partie.joueurs[0]);
        if (write(sockTCP, liste->partie.nom, 50) <= 0) {
            perror("Erreur à l'envoi de la liste des parties (nom)");
        }
        if (write(sockTCP, &liste->partie.nbJoueurs, sizeof(int)) <= 0) {
            perror("Erreur à l'envoi de la liste des parties (nbJoueurs)");
        }
        if (write(sockTCP, &liste->partie.port, sizeof(int)) <= 0) {
            perror("Erreur à l'envoi de la liste des parties (port)");
        }

    }
}