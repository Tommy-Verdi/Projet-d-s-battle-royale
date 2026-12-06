#include "calcul_score.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>


int calculer_score(int des[3])
{
    int score = 0;

    // triage du tableau de dés, c'est plus pratique pour les suites
    for (int i = 0; i < 3; i++) {
        int min = i;
        for (int j = i; j < 3; j++) {
            if (des[j] < des[min])
                min = j;
        }

        int tmp = des[min];
        des[min] = des[i];
        des[i]  = tmp;
    }

    fprintf(stdout, "%d - %d - %d : ", des[0], des[1], des[2]);
    if (des[0] == des[1] && des[1] == des[2]){
        score = 50 + des[0]; // triple identique
        fprintf(stdout, "triple !");
    }
    else if ((des[0] == des[1]) || (des[1] == des[2]) || des[0] == des[2]){
        score = 30 + des[0] + des[1] + des[2]; // double
        fprintf(stdout, "double !");
    }
    else if (des[2] == des[1] + 1 && des[1] == des[0] + 1){
        score = 25; // suite
        fprintf(stdout, "suite !");
    }
    else{
        score = des[0] + des[1] + des[2]; // somme simple
        fprintf(stdout, "simple !");    
    }
    fprintf(stdout," %d points\n", score);

    return score;
}