#include <stdio.h> // printf
#include <ctime> // time
#include <stdlib.h> // srand
#include "permuteur.h"

int main(int argc, char** argv) {
    srand((unsigned)time(NULL)); // Pour que le random() soit different d'une execution sur l'autre

    Permuteur * p = new Permuteur (12);
    for (int j=0; j<12; j++) {
        for (int i=0; i<12; i++)
            printf("%d  ",p->suivant());
        printf("\n");
    }

    return 0;
}

