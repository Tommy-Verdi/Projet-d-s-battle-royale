#include "Interface_client.h"
#include "client.h"
#include "gestion_TCP.h"
#include "lancer_des.h"

#define NB_MENU 10
/*

+-------+    +-------+    +-------+    +-------+    +-------+    +-------+
|       |    |     O |    | O     |    | O   O |    | O   O |    | O   O |
|   O   |    |       |    |   O   |    |       |    |   O   |    | O   O |
|       |    | O     |    |     O |    | O   O |    | O   O |    | O   O |
+-------+    +-------+    +-------+    +-------+    +-------+    +-------+

*/

char ASCII_DES[6][50] = {
    {"+-------+\n|       |\n|   O   |\n|       |\n+-------+"},
    {"+-------+\n|     O |\n|       |\n| O     |\n+-------+"},
    {"+-------+\n| O     |\n|   O   |\n|     O |\n+-------+"},
    {"+-------+\n| O   O |\n|       |\n| O   O |\n+-------+"},
    {"+-------+\n| O   O |\n|   O   |\n| O   O |\n+-------+"},
    {"+-------+\n| O   O |\n| O   O |\n| O   O |\n+-------+"}
};

void menus_init(int sockTCP, int sockUDP) {
    menus[0] = (menu_t) {
        sockUDP,
        sockTCP,
        "+-------------------+\n|  Menu principale  |\n+-------------------+",
    /*
            +-------------------+
            |  Menu principale  |
            +-------------------+
    */
        {"Créer une partie", "Rejoindre une partie", "Consulter scores", "Quitter"},
        4,
        -1
    };
    menus[0].fonctions = malloc(menus[0].nChoix * sizeof(void (*)(int, int, int)));
    menus[0].fonctions[0] = creer_partie;
    menus[0].fonctions[1] = rejoindre_partie;
    menus[0].fonctions[2] = afficher_score;
    menus[0].fonctions[3] = retour;

    printw("Menu 0 initialisé\n");
    refresh();

    menus[1] = (menu_t) {
        sockUDP,
        sockTCP,
        "+----------------------+\n|  Création de partie  |\n+----------------------+\n\n\tNombre de joueurs : 1 / 4",
    /*
        +----------------------+
        |  Création de partie  |
        +----------------------+
    */
        {"Lancer le jeu", "Retour"},
        2,
        0,
    };
    menus[1].fonctions = malloc(menus[1].nChoix * sizeof(void (*)(int, int, int)));
    menus[1].fonctions[1] = lancer_jeu;
    menus[1].fonctions[2] = retour;

    printw("Menu 1 initialisé\n");
    refresh();

    menus[2] = (menu_t) {
        sockUDP,
        sockTCP,
        "+------------------------+\n|  Attente du lancement  |\n+------------------------+\n\nJoueurs :\n",
/*
        +------------------------+
        |  Attente du lancement  |
        +------------------------+

        Joueurs :
*/
        {"Retour"},
        1,
        0
    };
    menus[2].fonctions = malloc(menus[2].nChoix * sizeof(void (*)(int, int, int)));
    menus[2].fonctions[0] = retour;

    printw("Menu 2 initialisé\n");
    refresh();

    menus[3] = (menu_t) {
        sockUDP,
        sockTCP,
        "+------------------------+\n|  Attente du lancement  |\n+------------------------+\n\nJoueurs :\n",
/*
        +------------------------+
        |  Attente du lancement  |
        +------------------------+

        Joueurs :
*/
        {"Lancer la partie requiert 4 joueurs", "Retour"},
        2,
        0
    };
    menus[3].fonctions = malloc(menus[3].nChoix * sizeof(void (*)(int, int, int)));
    menus[3].fonctions[0] = lancer_jeu;
    menus[3].fonctions[1] = retour;

    printw("Menu 3 initialisé\n");
    refresh();

    menus[4] = (menu_t) {
        sockUDP,
        sockTCP,
        " ",
/*  
        Joueur1 - 50pv          Joueur2 - 50pv

                Joueur x vs Joueur y
                Joueur x : 50pts
                Joueur y : 35pts

        Joueur3 - 50pv          Joueur4 - 50pv
*/
        {"Lancer dés", "Quitter"},
        2,
        0
    };
    menus[4].fonctions = malloc(menus[4].nChoix * sizeof(void (*)(int, int, int)));
    menus[4].fonctions[0] = jet_des;
    menus[4].fonctions[1] = retour;

    printw("Menu 4 initialisé\n");
    refresh();
}

void lancer_jeu(int sockTCP, int sockUDP, int menuPrecedent) {
    commencer_partie(sockTCP);
}

void jet_des(int sockTCP, int sockUDP, int pv) {
    int *jet = malloc(3 * sizeof(int));
    lancer_3d6(jet);
    clear();
    printw("\n\n%s\n\n%s\n\n%s\n\n%d - %d - %d\n\n", ASCII_DES[jet[0]-1], ASCII_DES[jet[1]-1], ASCII_DES[jet[2]-1], jet[0], jet[1], jet[2]);

    if (pv < 10 ) {
        int curPos = 0;
        while (curPos < 4) {
            clear();
            printw("\n\n%s\n\n%s\n\n%s\n\n%d - %d - %d\n\n", ASCII_DES[jet[0]-1], ASCII_DES[jet[1]-1], ASCII_DES[jet[2]-1], jet[0], jet[1], jet[2]);
            for (int i = 0; i < 3; i++) {
                if (curPos == i)
                    printw("> ");
                printw("Relancer %d\n", jet[i]);
            }
            if (curPos == 3)
                printw("> ");
            printw("Ne pas relancer\n");
            refresh();
            curPos = menu_input(curPos, 4, 4);
        }
        curPos -= 4;
        if (curPos < 3) {
            jet[curPos] = random_number(1, 6);
            clear();
            printw("\n\n%s\n\n%s\n\n%s\n\n%d - %d - %d", ASCII_DES[jet[0]-1], ASCII_DES[jet[1]-1], ASCII_DES[jet[2]-1], jet[0], jet[1], jet[2]);
        }
    }
    printw("\n\nAppuyez sur une touche pour continuer");
    getch();
    envoi_res_des(sockTCP, sockUDP, jet);
    free(jet);
}

void rejoindre_partie(int sockTCP, int sockUDP, int menuPrecedent) {
    char **liste;
    int *nbJoueurs;
    int *ports;
    int nbListe = liste_parties(sockTCP, sockUDP, &liste, &nbJoueurs, &ports);
    if (nbListe == 0) {
        for (int i = 0; i < nbListe; i++)
            free(liste[i]);
        free(liste);
        free(nbJoueurs);
        free(ports);
        printw("Aucune partie en cours actuellement\n\nAppuyer sur n'importe quelle touche poour revenir au menu principal");
        getch();
        changerMenu(0);
        return;
    }
    short unsigned curPos = 0;

    while (true) {
        clear();
        // Affiche les parties en cours sur le serveur
        for (int i = 0; i < nbListe; i++) {
            if (i == curPos)
                printw("> ");
            printw("%s (%d/4)\n", liste[i], nbJoueurs[i]);
        }
        if (curPos == nbListe)
            printw("\n> Retour");
        else 
            printw("\nRetour");

        printw("\n\n\n%d", curPos);
        refresh();
        curPos = menu_input(curPos, nbListe+1, nbListe+1);

        if (curPos >= nbListe+1) {
            curPos -= nbListe+1;
            if (curPos >= nbListe || nbJoueurs[curPos] < 4)
                break;
        }
    }

    // Rejoindre partie
    if (curPos < nbListe) {
        connexion_partie(ports[curPos], false, sockTCP, nbJoueurs[curPos]);
    }

    for (int i = 0; i < nbListe; i++)
        free(liste[i]);
    free(liste);
    free(nbJoueurs);
    free(ports);

    if (curPos == nbListe) {
        changerMenu(0);
    }

}

void creer_partie(int sockTCP, int sockUDP, int menuPrecedent) {
    printw("Créer partie\n");
    char *nomPartie = malloc(50);
    echo();
    printw("Nom de la partie : ");
    getstr(nomPartie);
    noecho();
    int port;

    Requete req;
    req.type = PARTIE;
    req.taille = 50;

    size_t taille = sizeof(Requete) + req.taille;

    char *data = (char *)malloc(taille);
    memcpy(data, &req, sizeof(Requete));
    memcpy(data + sizeof(Requete), nomPartie, req.taille);

    if (write(sockTCP, data, taille) <= 0) {
        perror("Erreur à l'envoie de la requete création de partie");
        getch();
        exit(1);
    }

    if (read(sockTCP, &port, sizeof(int)) <= 0) {
        perror("Erreur à la réception du port");
    }
    free(data);
    free(nomPartie);
    connexion_partie(port, true, sockTCP, 1);
}

/*void afficher_joueurs(int sockTCP, int sockUDP, int menuPrecedent) {
    printw("Afficher joueurs");
    int tailleListe;
    char **liste = liste_parties(sockTCP, sockUDP, &tailleListe);

    for (int i = 0; i < tailleListe; i++) {
        i%3==0?printw("\n%s",liste[i]):printw("\t%s", liste[i]);
    }

}*/

void afficher_score(int sockTCP, int sockUDP, int menuPrecedent) {
    printw("Afficher score");
    int score = get_score(sockTCP, sockUDP);
    printw("Score : %d", score);
}

void retour(int sockTCP, int sockUDP, int menuPrecedent) {
    printw("Retour");
    if (menuPrecedent==-1) {
        endwin();
        exit(0);
    }
    else
    metadata.menu_actuel=menuPrecedent;
}

void changerMenu(short numMenu) {
    printw("Changer menu");
    metadata.menu_actuel = numMenu;
}

void afficher_menu(int numMenu, unsigned short curPos) {
    printw("%s\n\n", menus[numMenu].message);
    for(int i = 0; i < menus[numMenu].nChoix; i++) {
        if(i == curPos) {
            printw("> %s <\n", menus[numMenu].choix[i]);      // Position du curseur
        } else {
            printw("%s\n", menus[numMenu].choix[i]);
        }
    }
    refresh();
}

unsigned short menu_input(unsigned short curPos, unsigned short nChoix, int n_max) {
    int input;
    flushinp();

    nodelay(stdscr, false);

    switch (input = getch())
    {
        case KEY_UP:
            curPos==0?curPos=nChoix-1:curPos--;
            break;

        case KEY_DOWN:
            curPos==nChoix-1?curPos=0:curPos++;
            break;

        case 10:                    // KEY_ENTER ne fonctionne pas, il faut utiliser 10
            curPos += n_max;
            break;
        
        case 3:
            fin(3);

        default:
            break;
    }
    printw("%d", input);
    return curPos;
}