#include "create_socket.h"
#include "Partie.h"
#include <sys/mman.h>
#include <stdbool.h>
#include "Requete.h"
#include "requetes_stats.h"

void gererServStats(Requete_stats req, char username[25], bool gagne, int *score[3], tableau_score *tab_score[])
{
    int sockUDP_stats = creerSocketUDP(htons(7777));
    if (sockUDP_stats == -1)
    {
        perror("creation socket UDP stats");
        exit(1);
    }
    int valeurs[] = {htons(0), htons(1), htons(2), htons(3), htons(4)};
        switch (req.type_requete)
        {
        case FIN_STATS: // FIN
            send(sockUDP_stats, &valeurs[0], sizeof(int), 0);
            fprintf(stdout, "fin");
            break;
        case LOGIN_USER: // LOGIN USER
            send(sockUDP_stats, &valeurs[1], sizeof(int), 0);
            send(sockUDP_stats, username, sizeof(char)*25, 0);
            break;
        case AFFICHER_SCORE: // AFFICHER SCORE
            send(sockUDP_stats, &valeurs[2], sizeof(int), 0);
            // reception de 3 entiers: score, nbvictoires, nbdefaites
            read(sockUDP_stats, score[0], sizeof(int));
            read(sockUDP_stats, score[1], sizeof(int));
            read(sockUDP_stats, score[2], sizeof(int));
            for (int i = 0; i < 3; i++)
            {
                *score[i] = ntohs(*score[i]);
            }
            break;
        case REGISTER_SCORE: // REGISTER SCORE
            send(sockUDP_stats, &valeurs[3], sizeof(int), 0);
            send(sockUDP_stats, &gagne, sizeof(bool), 0);
            break;
        case TABLEAU_SCORE: // TABLEAU SCORE
            send(sockUDP_stats, &valeurs[4], sizeof(int), 0);
            // reception du nom d'utilisateur, de 3 entiers: score, nbvictoires, nbdefaites. 
            char buffer[25];
            read(sockUDP_stats, buffer, sizeof(char)*25);
            int i =0;
            int size_tab_score = sizeof(tableau_score);
            tab_score = malloc(sizeof(size_tab_score));
            if (tab_score == NULL)
                {
                    perror("Erreur de malloc tab_score");
                    exit(1);
                }
            while (buffer[0] != '\0')
            {
                // reception de 3 entiers: score, nbvictoires, nbdefaites
                read(sockUDP_stats, score[0], sizeof(int));
                read(sockUDP_stats, score[1], sizeof(int));
                read(sockUDP_stats, score[2], sizeof(int));
                for (int i = 0; i < 3; i++)
                {
                    *score[i] = ntohs(*score[i]);
                }
                size_tab_score += sizeof(tableau_score);
                tab_score = realloc(tab_score, size_tab_score);
                if (tab_score == NULL)
                {
                    perror("Erreur de realloc tab_score");
                    exit(1);
                }
                strcpy(tab_score[i]->username, buffer);
                tab_score[i]->score = *score[0];
                tab_score[i]->nbvictoires = *score[1];
                tab_score[i]->nbdefaites = *score[2];
                read(sockUDP_stats, buffer, sizeof(char)*25);
                i++;
            }
            tab_score = NULL;
            // Liberation de la memoire
            free(tab_score);
    }
    close(sockUDP_stats);
}