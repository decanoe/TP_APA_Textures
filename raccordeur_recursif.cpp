#include "raccordeur_recursif.h"
#include <algorithm>
#include <iostream>

int RaccordeurRecursif::calculerRaccord(MatInt2* distances, int* coupe)
{
    int hauteur = distances->nLignes();
    int largeur = distances->nColonnes();
    
    MatInt2 costMatrix = MatInt2(hauteur, largeur);

    for(int i = 0; i < hauteur; i++){
        for(int j = 0; j < largeur; j++){
            costMatrix.set(i, j, -1);
        }
    }

    for(int i = 0; i < largeur; i++)
    {
        computeBestCut(distances, costMatrix, i, hauteur-1);
    }
    
    int costMin = costMatrix.get(hauteur-1, 0);
    int newI = 0;

    for(int i = 1; i < largeur; i++)
    {
        if(costMatrix.get(hauteur-1, i) < costMin)
        {
            costMin = costMatrix.get(hauteur-1, i);
            newI = i;
        }
    }

    buildBestCut(costMatrix, newI, hauteur-1, coupe);

    return costMin;
}

int RaccordeurRecursif::computeBestCut(MatInt2* distances, MatInt2& costMatrix, int x, int y)
{
    if (y <= 0) return 0;

    if(costMatrix.get(y,x) >= 0)
        return costMatrix.get(y,x);

    
    int costMin = computeBestCut(distances, costMatrix, x, y-1);
    if (x != 0)
    {
        int costL = computeBestCut(distances, costMatrix, x-1, y-1);
        costMin = std::min(costMin, costL);
    }
    if (x != distances->nColonnes()-1)
    {
        int costR = computeBestCut(distances, costMatrix, x+1, y-1);
        costMin = std::min(costMin, costR);
    }

    costMin += distances->get(y,x);

    costMatrix.set(y, x, costMin);

    return costMin;
}

void RaccordeurRecursif::buildBestCut(MatInt2& costMatrix, int x, int y, int* coupe)
{
    if (y <= 0) 
    {
        coupe[0] = x;
        return;
    }

    int costMin = costMatrix.get(y-1, x);
    int newX = x;

    if (x != 0)
    {
        int costL = costMatrix.get(y-1,x-1);
        if(costL < costMin)
        {
            costMin = costL;
            newX -= 1;
        }
    }
    if (x != costMatrix.nColonnes()-1)
    {
        int costR = costMatrix.get(y-1,x+1);
        if(costR < costMin)
            newX += 1;
    }

    coupe[y] = x;

    buildBestCut(costMatrix, newX, y-1, coupe);  
}

RaccordeurRecursif::~RaccordeurRecursif()
{
    // pas de ressources a liberer
}
