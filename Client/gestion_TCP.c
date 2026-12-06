#include "gestion_TCP.h"
#include <errno.h>
#include "client.h"
#include <netinet/in.h>
#include <arpa/inet.h>
#include "Menu.h"
#include "Interface_client.h"

#define PV_DEFAULT 30
#define TAILLEBUF 60
#define MULTICAST "230.42.42.42"

int sockTCP_partie;
int sockUDP;

bool connexion(int sockTCP, char adresse[15]) {
    // identifiants de la machine où tourne le serveur
    struct hostent *host_serveur;
    // identification socket d'écoute du serveur
    static struct sockaddr_in addr_serveur;

    host_serveur = gethostbyname(adresse);
    if (host_serveur == NULL)
    {
        perror("erreur récupération adresse serveur\n");
        exit(1);
    }

    // création de l'identifiant de la socket d'écoute du serveur
    bzero((char *)&addr_serveur, sizeof(addr_serveur));
    addr_serveur.sin_family = AF_INET;
    addr_serveur.sin_port = htons(atoi("30035"));
    memcpy(&addr_serveur.sin_addr.s_addr,
           host_serveur->h_addr_list[0],
           host_serveur->h_length);

    // connexion de la socket client locale à la socket coté serveur 
    if (connect(sockTCP, (struct sockaddr *)&addr_serveur,
                        sizeof(struct sockaddr_in)) == -1)
    {
        return false;
    }

    return true;
}

bool identification(int sockTCP, char pseudo[25]) {
    int nb_octets;
    int confirmation = 0;

    Requete req;
    req.type = CONNEXION;
    req.taille = sizeof(char)*25;

    fprintf(stdout, "taille requete = %ld\n", req.taille);

    size_t taille = sizeof(Requete) + req.taille;

    char *data = (char *)malloc(taille);
    memcpy(data, &req, sizeof(Requete));
    memcpy(data + sizeof(Requete), pseudo, req.taille);

    fprintf(stdout, "%s\n", data + sizeof(Requete));
    if (write(sockTCP, data, taille) <= 0) {
        perror("Erreur lors de l'identitication");
        return false;
    }

    free(data);

    nb_octets = read(sockTCP, &confirmation, sizeof(int));
    if (nb_octets <= 0) {
        perror("Erreur à la confirmation");
        fprintf(stdout, " ErrNo = %d\n", errno);
        return false;
    }

    fprintf(stdout, "confirmation : %d\n", confirmation);
    if (confirmation != 1) {
        perror("Identification refusée");
        return false;
    }
    
    return true;
}

void connexion_partie(int port, bool MJ, int socketMJ, int nbJoueurs) {
    int sockUDP;
    struct hostent *host_serveur;
    // identification socket d'écoute du serveur
    static struct sockaddr_in addr_serveur;

    host_serveur = gethostbyname(metadata.adresse_serveur);
    if (host_serveur == NULL)
    {
        perror("erreur récupération adresse serveur\n");
        getch();
        endwin();
        return;
    }

    // création de l'identifiant de la socket d'écoute du serveur
    bzero((char *)&addr_serveur, sizeof(addr_serveur));
    addr_serveur.sin_family = AF_INET;
    addr_serveur.sin_port = htons(port);
    addr_serveur.sin_addr.s_addr = htons(INADDR_ANY);

    sockTCP_partie = socket(AF_INET, SOCK_STREAM, 0);
    if (sockTCP_partie == -1)
    {
        perror("creation socket");
        getch();
        endwin();
        return;
    }

    // connexion de la socket client locale à la socket coté serveur 
    if (connect(sockTCP_partie, (struct sockaddr *)&addr_serveur,
                        sizeof(struct sockaddr_in)) == -1)
    {
        
        perror("erreur connexion serveur");
        getch();
        endwin();
        return;
    }

    if (identification(sockTCP_partie, metadata.pseudo) == false) {
        printf("Erreur identification\n");
        getch();
        endwin();
        return;
    }
    //}

    // setup MULTICAST
    sockUDP = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockUDP <= 0) {
        perror("Erreur à la création de la socket UDP");
        return;
    }

    struct ip_mreq mreq;
    mreq.imr_multiaddr.s_addr = inet_addr(MULTICAST);
    mreq.imr_interface.s_addr = htons(INADDR_ANY);
    if (setsockopt(sockUDP, IPPROTO_IP, IP_ADD_MEMBERSHIP, &mreq, sizeof(mreq)) < 0) {
        perror("Erreur lors de l'ajout au groupe multicast");
        close(sockUDP);
        return;
    }
    int un = 1; // Yes ! 
    if (setsockopt(sockUDP, SOL_SOCKET, SO_REUSEADDR, &un, sizeof(int)) < 0) {
        perror("Erreur lors de l'ajout au groupe multicast");
        close(sockUDP);
        return;
    }
    
    if (bind(sockUDP, (struct sockaddr *)&addr_serveur, sizeof(addr_serveur)) < 0) {
        perror("Erreur à la liaison UDP");
        close(sockUDP);
        return;
    }
    

    // Menu d'attente du lancement de la partie
    char menu_message[210];
    char menu_message_template[110];
    strcpy(menu_message_template, "+------------------------+\n|  Attente du lancement  |\n+------------------------+\n\nJoueurs :\n");
    strcpy(menu_message, menu_message_template);
    strcat(menu_message, metadata.pseudo);
    strcat(menu_message, "\n");

    int etat_partie = 0;
    char joueurs[4][25];

    strcpy(menus[2].message, menu_message);
    strcpy(menus[3].message, menu_message);

    // Salle d'attente
    socklen_t addrlen = sizeof(addr_serveur);
    while (etat_partie == 0) {
        clear();
        if (MJ)
            afficher_menu(3, 0);
        else
            afficher_menu(2, 0);

        if (MJ && nbJoueurs == 4) {
            int curPos = 0;
            //strcpy(menus[3].choix[0], "Lancer la partie");
            while (curPos < menus[3].nChoix) {
                clear();
                afficher_menu(3, curPos);
                curPos = menu_input(curPos, menus[3].nChoix, menus[3].nChoix);
                refresh();
            }
            menus[3].fonctions[curPos - menus[3].nChoix](sockTCP_partie, sockUDP, 0);
        }

        refresh();

        Requete multicast_requete;
        if (recvfrom(sockUDP, &multicast_requete, sizeof(Requete), 0, (struct sockaddr *)&addr_serveur, &addrlen) <= 0) {
            perror("Erreur à la réception requete multicast");
            close(sockUDP);
            close(sockTCP_partie);
            return;
        }

        switch(multicast_requete.type) {
            case MAJ:
                strcpy(menu_message, menu_message_template);
                if (recvfrom(sockUDP, &nbJoueurs, sizeof(int), 0, (struct sockaddr *)&addr_serveur, &addrlen) <= 0) {
                    perror("Erreur réception nombre joueurs");
                    close(sockUDP);
                    close(sockTCP_partie);
                    return;
                }
                for (int i = 0; i < nbJoueurs; i++) {
                    if (recvfrom(sockUDP, joueurs[i], 25, 0, (struct sockaddr *)&addr_serveur, &addrlen) <= 0) {
                        perror("Erreur réception pseudo joueur");
                        close(sockUDP);
                        close(sockTCP_partie);
                        return;
                    }
                    strcat(menu_message, joueurs[i]);
                    strcat(menu_message, "\n");
                }
                if (MJ)
                    strcpy(menus[3].message, menu_message);
                else
                    strcpy(menus[2].message, menu_message);
                break;

            case PARTIE:
                if (recvfrom(sockUDP, &etat_partie, sizeof(int), 0, (struct sockaddr *)&addr_serveur, &addrlen) <= 0) {
                    perror("Erreur réception etat partie");
                    close(sockUDP);
                    close(sockTCP_partie);
                    return;
                }
                break;

            default:
                printw("Erreur : requête invalide : %d\n", multicast_requete.type);
                getch();
                return;
        }
    }

    // Déroulement de la partie
    int pv[4] = {PV_DEFAULT, PV_DEFAULT, PV_DEFAULT, PV_DEFAULT};
    char message_partie[300];
    for (int i = 0; i < 4; i++) {
        char tmpJ[50];
        sprintf(tmpJ, "%s - %dpv\t\t\t", joueurs[i], pv[i]);
        if (i == 1)
            strcat(tmpJ, "\n\n\n\n\n");
        strcat(message_partie, tmpJ);
    }
    strcpy(menus[4].message, message_partie);

    while (etat_partie == 1) {
        clear();
        afficher_menu(4, 0);
        refresh();
        int joueur_actuel = -1;
        char duel[2][25];
        int scores[2];
        int curPos = 0;

        Requete multicast_requete;
        if (recvfrom(sockUDP, &multicast_requete, sizeof(Requete), 0, (struct sockaddr *)&addr_serveur, &addrlen) <= 0) {
            empoigneur_deconnexion(0);
        }
        printw("Requete reçu de type %d\n", multicast_requete.type);
        //getch();
        switch(multicast_requete.type) {
            case DUEL:
                // Réception des pseudos des joueurs du duel
                if (recvfrom(sockUDP, duel[0], 25, 0, (struct sockaddr *)&addr_serveur, &addrlen) <= 0) {
                    perror("Erreur à la réception requete multicast");
                    empoigneur_deconnexion(0);
                    return;
                }
                printw("Duel J1 : %s\n", duel[0]);
                //getch();
                if (recvfrom(sockUDP, duel[1], 25, 0, (struct sockaddr *)&addr_serveur, &addrlen) <= 0) {
                    perror("Erreur à la réception requete multicast");
                    empoigneur_deconnexion(0);
                    return;
                }
                printw("Duel J2 : %s\n", duel[1]);
                //getch();
                // Joueur actuel prend la valeur de l'index joueurs dont c'est le tour
                do {
                    joueur_actuel++;
                }while(strcmp(duel[0], joueurs[joueur_actuel]) != 0 && joueur_actuel < 3);

                if (joueur_actuel > 3) {
                    perror("Erreur : joueur introuvable");
                    empoigneur_deconnexion(0);
                    return;
                }

                // Mise à jour du menu pour afficher le duel
                bzero(menus[4].message, 300);
                for (int i = 0; i < 4; i++) {
                    char tmpJ[50];
                    sprintf(tmpJ, "%s - %dpv\t\t\t", joueurs[i], pv[i]);
                    if (i == 2) {
                        char tmp[255];
                        sprintf(tmp, "\n\n\t\t%s vs %s\n\n", duel[0], duel[1]);
                        strcat(menus[4].message, tmp);
                    }
                    strcat(menus[4].message, tmpJ);
                }
                clear();
                afficher_menu(4, 0);
                refresh();

                // Si le client est le joueur actuel
                if (strcmp(joueurs[joueur_actuel], metadata.pseudo) == 0) {
                    while (curPos < menus[4].nChoix){
                        clear();
                        afficher_menu(4, curPos);
                        refresh();
                        curPos = menu_input(curPos, menus[4].nChoix, menus[4].nChoix);
                    }

                    menus[4].fonctions[curPos - menus[4].nChoix](sockTCP_partie, sockUDP, pv[joueur_actuel]);
                }

                // Réception du score du J1
                if (recvfrom(sockUDP, &scores[0], sizeof(int), 0, (struct sockaddr *)&addr_serveur, &addrlen) <= 0) {
                    perror("Erreur à la réception du score J1");
                    fin_partie(sockTCP_partie, sockUDP, "La Partie est annulée !", MJ);
                    return;
                }

                if (scores[0] == -1) {
                    empoigneur_deconnexion(0);
                    return;
                }

                // Mise à jour du menu pour afficher le score
                bzero(menus[4].message, 300);
                for (int i = 0; i < 4; i++) {
                    char tmpJ[50];
                    sprintf(tmpJ, "%s - %dpv\t\t\t", joueurs[i], pv[i]);
                    if (i == 2) {
                        char tmp[255];
                        sprintf(tmp, "\n\n\t\t%s vs %s\n\t\t%s : %d\n\n", duel[0], duel[1], duel[0], scores[0]);
                        strcat(menus[4].message, tmp);
                    }
                    strcat(menus[4].message, tmpJ);
                }
                clear();
                afficher_menu(4, 0);
                refresh();

                // Mise à jour du joueur actuel
                joueur_actuel = -1;
                do {
                    joueur_actuel++;
                }while(strcmp(duel[1], joueurs[joueur_actuel]) != 0 && joueur_actuel < 3);
                if (joueur_actuel > 3) {
                    perror("Erreur : joueur introuvable");
                    empoigneur_deconnexion(0);
                    return;
                }
                // Si le client est le joueur actuel
                if (strcmp(joueurs[joueur_actuel], metadata.pseudo) == 0) {
                    while (curPos < menus[4].nChoix){
                        clear();
                        afficher_menu(4, curPos);
                        refresh();
                        curPos = menu_input(curPos, menus[4].nChoix, menus[4].nChoix);
                    }

                    menus[4].fonctions[curPos - menus[4].nChoix](sockTCP_partie, sockUDP, pv[joueur_actuel]);
                }

                // Réception du score J2
                if (recvfrom(sockUDP, &scores[1], sizeof(int), 0, (struct sockaddr *)&addr_serveur, &addrlen) <= 0) {
                    perror("Erreur à la réception du score J2");
                    empoigneur_deconnexion(0);
                    return;
                }

                if (scores[1] == -1) {
                    empoigneur_deconnexion(0);
                    return;
                }

                // Mise à jour du menu pour afficher le score
                bzero(menus[4].message, 300);
                for (int i = 0; i < 4; i++) {
                    char tmpJ[50];
                    sprintf(tmpJ, "%s - %dpv\t\t\t", joueurs[i], pv[i]);
                    if (i == 2) {
                        char tmp[255];
                        sprintf(tmp, "\n\n\t\t%s vs %s\n\t\t%s : %d\n\t\t%s : %d\n\n", duel[0], duel[1], duel[0], scores[0], duel[1], scores[1]);
                        strcat(menus[4].message, tmp);
                    }
                    strcat(menus[4].message, tmpJ);
                }
                clear();
                afficher_menu(4, 0);
                refresh();
                sleep(1);
                break;
            case MAJ:
                for (int i = 0; i < 4; i++) {
                    char tmp[25];
                    // Réception du pseudo 
                    if (recvfrom(sockUDP, tmp, 25, 0, (struct sockaddr *)&addr_serveur, &addrlen) <= 0) {
                        perror("Erreur réception pv");
                        empoigneur_deconnexion(0);
                        return;
                    }

                    // Recherche de l'indice correspondant
                    joueur_actuel = -1;
                    do {
                        joueur_actuel++;
                    }while(strcmp(tmp, joueurs[joueur_actuel]) != 0 && joueur_actuel < 3);
                    if (joueur_actuel > 3) {
                        perror("Erreur : joueur introuvable");
                        empoigneur_deconnexion(0);
                        return;
                    }
                    // Réception et mise à jour des pv 
                    if (recvfrom(sockUDP, &pv[joueur_actuel], sizeof(int), 0, (struct sockaddr *)&addr_serveur, &addrlen) <= 0) {
                        perror("Erreur réception pv");
                        empoigneur_deconnexion(0);
                        return;
                    }
                }
                clear();
                afficher_menu(4, curPos);
                refresh();
                break;

            case FIN:
                etat_partie = 2;
                char vainqueur[25];
                if (recvfrom(sockUDP, vainqueur, sizeof(char)*25, 0, (struct sockaddr *)&addr_serveur, &addrlen) <= 0) {
                    perror("Erreur réception etat partie");
                    empoigneur_deconnexion(0);
                }

                fin_partie(sockTCP_partie, sockUDP, vainqueur, MJ);
                break;

            default:
                printw("Erreur : requête invalide\n");
                getch();
                empoigneur_deconnexion(0);
                return;
        }

        /*clear();
        afficher_menu(partie, curPos);
        curPos = menu_input(curPos, 2, 2);

        if (curPos == 3) 
            partie.fonctions[1];
        else if (curPos == 2) {
        }*/
    }

    // Fin de la partie

}

void empoigneur_deconnexion(int sig) {
    close(sockTCP_partie);
    close(sockUDP);
    printw("Un joueur s'est déconnecté de la partie, celle-ci à donc été annulé\n\nAppuyer sur une touche pour revenir au menu principal\n");
    flushinp();
    refresh();
    getch();
    changerMenu(0);
}

bool envoi_res_des(int sockTCP, int sockUDP, int *res) {
    int nb_octets;

    Requete req;
    req.type = RES_LANCE_DES;
    req.taille = sizeof(int) * 3;

    int taille = sizeof(Requete) + req.taille;

    char *data = (char *)malloc(taille);
    memcpy(data, &req, sizeof(Requete));
    memcpy(data + sizeof(Requete), res, req.taille);


    if (write(sockTCP, data, taille) <= 0) {
        perror("Erreur à l'envoie des dés");
        free(data);
        return false;
    }

    free(data);
    
    return true;
}

int get_score(int sockTCP, int sockUDP) {       // Oui le nom est en anglais alors que les autres sont en français, fight me #ThugLife
    char message[TAILLEBUF];
    int reponse;
    int nb_octets;

    Requete req;
    req.type = CONSULTER_SCORE;
    req.taille = 0;

    int taille = sizeof(Requete) + req.taille;

    char *data = (char *)malloc(taille);
    memcpy(data, &req, sizeof(Requete));
    memcpy(data + sizeof(Requete), "", req.taille);

    if (write(sockTCP, data, taille) <= 0) {
        perror("Erreur à l'envoie de la demande score");
        free(data);
        return -1;
    }
    nb_octets = read(sockUDP, &reponse, sizeof(reponse));
    if (nb_octets == -1) {
        perror("Erreur à la réception du score");
        free(data);
        return -1;
    }

    free(data);
    return reponse;
}

int liste_parties(int sockTCP, int sockUDP, char ***liste, int **nbJoueurs, int **ports) {
    int nb_octets;
    int tailleListe = 0;

    Requete req;
    req.type = LISTE;
    req.taille = 1;

    int taille = sizeof(Requete) + req.taille;

    char *data = (char *)malloc(taille);
    memcpy(data, &req, sizeof(Requete));
    memcpy(data + sizeof(Requete), "a", req.taille);

    if (write(sockTCP, data, taille) <= 0) {
        perror("Erreur à l'envoi de la demande de liste des parties");
        free(data);
        return 0;
    }
    nb_octets = read(sockTCP, &tailleListe, sizeof(int));
    if (nb_octets == -1) {
        perror("Erreur à la réception de la liste des parties");
        free(data);
        return 0;
    }

    free(data);

    //fprintf(stderr, "Taille liste = %d\n", tailleListe);
    
    *liste = malloc(tailleListe * sizeof(char *));
    *ports = malloc(tailleListe * sizeof(int));
    *nbJoueurs = malloc(tailleListe * sizeof(int));
    for (int i = 0; i < tailleListe; i++) {
        (*liste)[i] = malloc(50);

        nb_octets = read(sockTCP, (*liste)[i], 50);
        if (nb_octets == -1) {
            perror("Erreur à la réception de la liste des parties (nom)");
        }

        nb_octets = read(sockTCP, &(*nbJoueurs)[i], sizeof(int));
        if (nb_octets == -1) {
            perror("Erreur à la réception de la liste des parties (nbJoueurs)");
        }

        nb_octets = read(sockTCP, &(*ports)[i], sizeof(int));
        if (nb_octets == -1) {
            perror("Erreur à la réception de la liste des parties (ports)");
        }

        fprintf(stderr, "Partie %d : %s (%d/4) port %d\n", i, (*liste)[i], (*nbJoueurs)[i], (*ports)[i]);
    }
    
    return tailleListe;
}

void fin_partie(int sockTCP_partie, int sockUDP, char vainqueur[25], bool MJ) {
    close(sockTCP_partie);
    close(sockUDP);
    clear();
    printw("\n\n\n\t\tVainqueur : %s\n\n\n\nAppuyer sur n'importe que touche pour revenir au menu principal", vainqueur);
    flushinp();
    getch();
    changerMenu(0);
}

void commencer_partie(int sockTCP) {
    int un = 1; // Yes !

    if (write(sockTCP, &un, sizeof(int)) <= 0) {
        perror("Erreur à l'envoie de la requete commencer partie");
        fin(0);
    }
}