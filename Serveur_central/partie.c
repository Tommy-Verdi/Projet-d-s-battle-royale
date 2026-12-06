#include "Partie.h"
#include "serveur.h"
#include "calcul_score.h"
#include <signal.h>

int sockTCP[4];
int sockUDP;

void creer_partie(int sockMJ, Utilisateur mj, struct Partie *partie, char *multicast)
{
    Utilisateur users[4];
    users[0] = mj;
    int socket_ecoute;
    int lien_socket_user[4];

    if (write(sockMJ, &partie->port, sizeof(int)) <= 0)
    {
        perror("Erreur lors de l'envoie du port");
        exit(1);
    }

    // Setup pour le multicast
    struct sockaddr_in addr;
    sockUDP = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockUDP == -1)
    {
        perror("Erreur lors de la créarion de la socket UDP Partie");
        exit(1);
    }

    int un = 1; // Yes !
    if (setsockopt(sockUDP, SOL_SOCKET, SO_REUSEADDR, &un, sizeof(int)) < 0)
    {
        perror("Erreur lors du setsocket");
        exit(1);
    }

    bzero((char *)&addr, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(partie->port);
    addr.sin_addr.s_addr = inet_addr("230.42.42.42");

    /*memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr("230.42.42.42");
    addr.sin_port = htons(partie->port);*/

    // Création sockets TCP
    static struct sockaddr_in addr_client;
    int lg;
    lien_socket_user[0] = 0;

    fprintf(stdout, "Port de la partie : %d", partie->port);
    socket_ecoute = creerSocketTCP(partie->port);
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
    lg = sizeof(struct sockaddr_in);
    fprintf(stdout, "Partie créée");

    for (int i = 0; i < 4; i++)
    {
        fprintf(stdout, "En attente de joueurs... (%d/4)\n", i);
        sockTCP[i] = accept(socket_ecoute, (struct sockaddr *)&addr_client, &lg);
        if (sockTCP[i] == -1)
        {
            perror("Echec création de la socket sockTCP[i]");
            exit(1);
        }
        fprintf(stdout, "Connexion acceptée\n");
        int nb_octets;
        Requete req;
        nb_octets = read(sockTCP[i], &req, sizeof(Requete));
        if (nb_octets <= 0)
        {
            perror("Erreur à la réception de la requete de connexion");
            exit(1);
        }

        identification(sockTCP[i], &users[i], req);
        printf("%s connecté\n", users[i].username);
        strcpy(partie->joueurs[partie->nbJoueurs], users[i].username);
        partie->nbJoueurs++;

        req.type_requete = MAJ;
        req.taille_requete = 25 * partie->nbJoueurs;

        usleep(500);

        if (sendto(sockUDP, &req, sizeof(Requete), 0, (struct sockaddr *)&addr, sizeof(addr)) <= 0)
        {
            perror("Erreur à la mise à jour nouveau joueur");
            exit(1);
        }
        if (sendto(sockUDP, &partie->nbJoueurs, sizeof(int), 0, (struct sockaddr *)&addr, sizeof(addr)) <= 0)
        {
            perror("Erreur à la mise à nombre joueurs");
            exit(1);
        }

        for (int j = 0; j < partie->nbJoueurs; j++)
        {
            if (sendto(sockUDP, users[j].username, 25, 0, (struct sockaddr *)&addr, sizeof(addr)) <= 0)
            {
                perror("Erreur à la mise à jour nouveau joueur");
                exit(1);
            }
        }
    }

    close(socket_ecoute);
    int lancer_partie = 0;
    fprintf(stdout, "4 joueurs connectés, en attente du lancement\n");
    if (read(sockTCP[0], &lancer_partie, sizeof(int)) <= 0)
    {
        perror("Erreur lancement de partie");
        exit(1);
    }

    Requete commencer;
    commencer.type_requete = PARTIE;
    commencer.taille_requete = sizeof(int);

    usleep(500);

    if (sendto(sockUDP, &commencer, sizeof(Requete), 0, (struct sockaddr *)&addr, sizeof(addr)) <= 0)
    {
        perror("Erreur à l'envoie de commencer");
        exit(1);
    }

    usleep(100);

    if (sendto(sockUDP, &lancer_partie, sizeof(int), 0, (struct sockaddr *)&addr, sizeof(addr)) <= 0)
    {
        perror("Erreur à l'envoie de commencer");
        exit(1);
    }

    Partie_en_cours(users, *partie, multicast);
}

void Partie_en_cours(Utilisateur users[4], struct Partie partie, char *multicast)
{
    srand(time(NULL));
    int lien_socket_user[4] = {0, 1, 2, 3};
    short unsigned pool = 4;
    struct sockaddr_in addr;
    bzero((char *)&addr, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(partie.port);
    addr.sin_addr.s_addr = inet_addr("230.42.42.42");

    joueurs_init(users); // Initialisation du score et des PVs des joueurs

    // Boucle principale
    while (pool > 1)
    {
        int jet[3];
        int nb_octets;
        // Sélection aléatoire de deux joueurs pour un duel
        int j1 = rand() % pool;
        int j2;
        do
        {
            j2 = rand() % pool;
        } while (j2 == j1);

        // Envoi des joueurs sélectionnés
        Requete duel;
        duel.type_requete = DUEL;
        duel.taille_requete = 50;

        usleep(500);

        if (sendto(sockUDP, &duel, sizeof(Requete), 0, (struct sockaddr *)&addr, sizeof(addr)) == -1)
        {
            perror("Erreur lors de l'envoi du duel");
            exit(1);
        }
        usleep(500);
        if (sendto(sockUDP, users[j1].username, 25, 0, (struct sockaddr *)&addr, sizeof(addr)) == -1)
        {
            perror("Erreur lors de l'envoi du duel");
            exit(1);
        }
        usleep(500);
        if (sendto(sockUDP, users[j2].username, 25, 0, (struct sockaddr *)&addr, sizeof(addr)) == -1)
        {
            perror("Erreur lors de l'envoi du duel");
            exit(1);
        }
        printf("Joueurs sélectionnés : %s et %s\n", users[j1].username, users[j2].username);
        // Vérification que les clients ont bien reçu

        // Lancer de dés de J1
        fprintf(stdout, "En attente du jet de dés de %s\n", users[j1].username);
        reception_jet_des(sockTCP[lien_socket_user[j1]], jet, partie);
        // Calcul du score
        users[j1].score = calculer_score(jet);
        // Envoi du score aux joueurs
        usleep(500);

        if (sendto(sockUDP, &users[j1].score, sizeof(int), 0, (struct sockaddr *)&addr, sizeof(addr)) == -1)
        {
            perror("Erreur lors de l'envoi du score de J1");
            exit(1);
        }
        // Lancer de dés de J2
        fprintf(stdout, "En attente du jet de dés de %s\n", users[j2].username);
        reception_jet_des(sockTCP[lien_socket_user[j2]], jet, partie);
        // Calcul du score
        users[j2].score = calculer_score(jet);
        // Envoi du score aux joueurs
        usleep(500);

        if (sendto(sockUDP, &users[j2].score, sizeof(int), 0, (struct sockaddr *)&addr, sizeof(addr)) == -1)
        {
            perror("Erreur lors de l'envoi du score de J2");
            exit(1);
        }
        // Mise à jour des pv
        resultat_round(&users[j1], &users[j2]);
        // Intéraction spécial

        // Check des pvs de tous les joueurs
        short discalifier = check_pv(users, pool);
        if (discalifier >= 0)
        {
            if (discalifier != pool)
            {
                fprintf(stdout, "%s discalifié !\n", users[discalifier].username);
                Utilisateur tmpUser = users[discalifier];
                users[discalifier] = users[pool - 1];
                users[pool - 1] = tmpUser;

                int tmpLien = lien_socket_user[discalifier];
                lien_socket_user[discalifier] = lien_socket_user[pool - 1];
                lien_socket_user[pool - 1] = tmpLien;
            }
            pool--;
        }

        // Mise à jour globale
        Requete req;
        req.type_requete = MAJ;
        req.taille_requete = (sizeof(int) + sizeof(char) * 25) * 4;
        sleep(2);
        if (sendto(sockUDP, &req, sizeof(Requete), 0, (struct sockaddr *)&addr, sizeof(addr)) == -1)
        {
            perror("Erreur lors de l'envoi de la mise à jour");
            exit(1);
        }
        for (int i = 0; i < 4; i++)
        {
            usleep(200);
            if (sendto(sockUDP, &users[i].username, 25, 0, (struct sockaddr *)&addr, sizeof(addr)) == -1)
            {
                perror("Erreur lors de l'envoi de la mise à jour");
                exit(1);
            }
            usleep(200);
            if (sendto(sockUDP, &users[i].pv, sizeof(int), 0, (struct sockaddr *)&addr, sizeof(addr)) == -1)
            {
                perror("Erreur lors de l'envoi de la mise à jour");
                exit(1);
            }
        }
    }

    // Fin de partie
    // Annonce du vainqueur
    Requete fin;
    fin.type_requete = FIN;
    fin.taille_requete = 25;

    usleep(500);

    if (sendto(sockUDP, &fin, sizeof(Requete), 0, (struct sockaddr *)&addr, sizeof(addr)) == -1)
    {
        perror("Erreur lors de l'envoi du vainqueur");
        exit(1);
    }

    usleep(500);

    if (sendto(sockUDP, &users[0].username, 25, 0, (struct sockaddr *)&addr, sizeof(addr)) == -1)
    {
        perror("Erreur lors de l'envoi du vainqueur");
        exit(1);
    }

    // Debut Gesion serveur stats
    Requete_stats req_stats;
    // Mise à jours des stats sur le serveur stat
    req_stats.type_requete = LOGIN_USER;
    gererServStats(req_stats, users[0].username, NULL, NULL, NULL);
    req_stats.type_requete = REGISTER_SCORE;
    gererServStats(req_stats, NULL, true, NULL, NULL);
    for (int i = 1; i < 4; i++)
    {
        req_stats.type_requete = LOGIN_USER;
        gererServStats(req_stats, users[i].username, NULL, NULL, NULL);
        req_stats.type_requete = REGISTER_SCORE;
        gererServStats(req_stats, NULL, false, NULL, NULL);
    }
    // Fin Gestion serveur stats

    // Fin des connexions et destruction de la partie
    for (int i = 0; i < 4; i++)
        close(sockTCP[i]);

    close(sockUDP);
}

void empoigneur_deconnexion(struct Partie partie)
{
    for (int i = 0; i < 4; i++)
    {
        close(sockTCP[i]);
    }

    struct sockaddr_in addr;
    bzero((char *)&addr, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(partie.port);
    addr.sin_addr.s_addr = inet_addr("230.42.42.42");

    int moins_un = -1; // Yes !

    if (sendto(sockUDP, &moins_un, sizeof(int), 0, (struct sockaddr *)&addr, sizeof(addr)) == -1)
    {
        perror("Erreur lors de l'envoi de l'erreur");
    }

    close(sockUDP);
    fprintf(stderr, "Un joueur s'est déconnecté de la partie");
}

void joueurs_init(Utilisateur users[4])
{
    for (int i = 0; i < 4; i++)
    {
        users[i].score = 0;
        users[i].pv = PV_DEFAULT;
    }
}

void resultat_round(Utilisateur *joueur1, Utilisateur *joueur2)
{
    if (joueur1->score > joueur2->score)
    {
        joueur2->pv -= joueur1->score - joueur2->score;
        if (joueur2->pv < 0)
            joueur2->pv = 0;
    }
    else if (joueur1->score < joueur2->score)
    {
        joueur1->pv -= joueur2->score - joueur1->score;
        if (joueur1->pv < 0)
            joueur1->pv = 0;
    }
    else
    {
        // Intéraction spécial ?
    }
    fprintf(stdout, "J1 score : %d\nJ2 score : %d\n", joueur1->score, joueur2->score);
    // Reset du score
    joueur1->score = 0;
    joueur2->score = 0;
}

short check_pv(Utilisateur users[4], int pool)
{
    for (int i = 0; i < pool; i++)
    {
        if (users[i].pv <= 0)
        {
            return i;
        }
    }

    return -1;
}

void reception_jet_des(int sockTCP, int jet[3], struct Partie partie)
{
    Requete des;
    int nb_octets = read(sockTCP, &des, sizeof(Requete));
    if (nb_octets <= 0)
    {
        perror("Erreur réception requete");
        empoigneur_deconnexion(partie);
    }

    nb_octets = read(sockTCP, jet, des.taille_requete);
    if (nb_octets <= 0)
    {
        perror("Erreur réception jet");
        empoigneur_deconnexion(partie);
    }
}