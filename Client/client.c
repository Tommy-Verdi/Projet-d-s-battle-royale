#include <unistd.h>
#include <sys/types.h>
#include <errno.h>
#include <sys/stat.h>
#include <signal.h>
#include "Interface_client.h"
#include "client.h"
#include "Metadata.h"
#include <time.h>

MetaData metadata;
menu_t menus[NB_MENU];

void fin(int signal) { // Pour terminer ncurses en cas de ctr-c
    printw("...Fin du programme...\t(%d)", signal);
    getch();
    endwin();
    exit(0);
}

int main(int argc, char *argv[])
{
    srand(time(NULL));
    metadata.menu_actuel = 0;
    signal(SIGINT, fin);    // ^C
    //signal(SIGSEGV, fin); // Segmentation fault
    signal(SIGABRT, fin); // Abnormal termination
    signal(SIGFPE, fin);  // Floating-point exception
    signal(SIGILL, fin); // Illegal instruction
    initscr();
    raw();
    keypad(stdscr, TRUE);
    //noecho();


    unsigned short curPos; // position du curseur
    char pseudo[25];
    char adresse[15];
    char port[10];

    printw("Entrez un pseudo : ");
    refresh();
    getstr(pseudo);
    printw("%s\n", pseudo);
    strcpy(metadata.pseudo, pseudo);
    printw("Entrez l'adresse du serveur : ");
    refresh();
    getstr(adresse);
    printw("%s\n", adresse);
    strcpy(metadata.adresse_serveur, adresse);
    refresh();
    printw("Entrez le port du serveur : ");
    refresh();
    getstr(port);
    printw("%s\n", port);

    noecho();

    struct stat st;
    
    // socket locale coté client
    int sockTCP;
    int sockUDP;
    // création socket TCP
    sockTCP = socket(AF_INET, SOCK_STREAM, 0);
    if (sockTCP == -1)
    {
        perror("creation socket");
        endwin();
        exit(1);
    }
    // identifiants de la machine où tourne le serveur
    struct hostent *host_serveur;
    // identification socket d'écoute du serveur
    static struct sockaddr_in addr_serveur;

    host_serveur = gethostbyname(adresse);
    if (host_serveur == NULL)
    {
        perror("erreur récupération adresse serveur\n");
        endwin();
        exit(1);
    }

    // création de l'identifiant de la socket d'écoute du serveur
    bzero((char *)&addr_serveur, sizeof(addr_serveur));
    addr_serveur.sin_family = AF_INET;
    addr_serveur.sin_port = htons(atoi(port));
    memcpy(&addr_serveur.sin_addr.s_addr,
           host_serveur->h_addr_list[0],
           host_serveur->h_length);

    // connexion de la socket client locale à la socket coté serveur 
    if (connect(sockTCP, (struct sockaddr *)&addr_serveur,
                        sizeof(struct sockaddr_in)) == -1)
    {
        
        perror("erreur connexion serveur");
        endwin();
        exit(1);
    }

    printw("Connexion établie, identification en cours...\n");
    refresh();

    if (identification(sockTCP, pseudo) == false) {
        printf("Erreur identification\n");
        sleep(5);
        endwin();
        exit(1);
    }

    printw("Identification réussis\n");
    refresh();

    menus_init(sockTCP, sockUDP);

    printw("Menus initialisés\n");
    refresh();

    bool continuer = true;

    while (continuer) {
        endwin();
        initscr();
        raw();
        keypad(stdscr, TRUE);

        flushinp();
        curPos = 0;
        clear();
        while(curPos < NB_MENU) {       // Appuyer sur entrer incrémente curPos de NB_MENU
            afficher_menu(metadata.menu_actuel, curPos);
            printw("\n\n\n%d", curPos);     // Pour debug
            refresh();
            curPos = menu_input(curPos, menus[metadata.menu_actuel].nChoix, NB_MENU);
            clear();
        }

        menus[metadata.menu_actuel].fonctions[curPos - NB_MENU](sockTCP, sockUDP, menus[metadata.menu_actuel].menuPrecedent);   // Appel de méthode 
    }

    endwin();
    return 0;

}