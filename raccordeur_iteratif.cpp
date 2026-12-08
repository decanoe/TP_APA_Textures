#include "raccordeur_iteratif.h"
#include <iostream>
#include <algorithm>

int RaccordeurIteratif::calculerRaccord(MatInt2* distances, int* coupe)
{
    int** costs = new int*[distances->nLignes()];

    for (int y = 0; y < distances->nLignes(); y++)
    {
        costs[y] = new int[distances->nColonnes()];
        for (int x = 0; x < distances->nColonnes(); x++)
        {
            if (y == 0) costs[y][x] = distances->get(y, x);
            else {
                int cost = costs[y-1][x];
                if (x > 0) cost = std::min(cost, costs[y-1][x-1]);
                if (x < distances->nColonnes()-1) cost = std::min(cost, costs[y-1][x+1]);
                costs[y][x] = cost + distances->get(y, x);
            }
        }
    }

    int lastY = distances->nLignes()-1;
    int x = 0;
    for (int i = 1; i < distances->nColonnes(); i++) if (costs[lastY][x] > costs[lastY][i]) x = i;
    int optCost = costs[lastY][x];

    coupe[lastY] = x;
    for (int y = lastY-1; y >= 0; y--)
    {
        int a = std::max(x-1, 0);
        int b = std::min(x+1, distances->nColonnes()-1);
        x = a;
        for (int i = a+1; i <= b; i++) if (costs[y][x] > costs[y][i]) x = i;

        coupe[y] = x;
    }

    for (int y = 0; y < distances->nLignes(); y++) delete[] costs[y];
    delete[] costs;

    return optCost;
}

RaccordeurIteratif::~RaccordeurIteratif()
{
    // pas de ressources a liberer
}
