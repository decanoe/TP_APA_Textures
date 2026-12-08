#include "raccordeur_recursif_naif.h"
#include <algorithm>

int RaccordeurRecursifNaif::calculerRaccord(MatInt2* distances, int* coupe)
{
    int largeur = distances->nColonnes();
    int cost = -1;
    int root;

    for (int x = 0; x < largeur; x++) {
        int temp_cost = computeBestCut(distances, x, 0);
        if (cost != -1 && temp_cost < cost) {
            cost = temp_cost;
            root = x;
        }
    }
    buildBestCut(distances, root, 0, cost, coupe);

    return cost;
}
int RaccordeurRecursifNaif::computeBestCut(MatInt2* distances, int x, int y) const {
    if (y >= distances->nLignes() - 1) return distances->get(y, x);
    int result = computeBestCut(distances, x, y+1);
    if (x > 0) result = std::min(result, computeBestCut(distances, x-1, y+1));
    if (x < distances->nColonnes() - 1) result = std::min(result, computeBestCut(distances, x+1, y+1));
    return result + distances->get(y, x);
}
bool RaccordeurRecursifNaif::buildBestCut(MatInt2* distances, int x, int y, int cost, int* cut) const {
    cost -= distances->get(y, x);
    if (cost < 0) return false;

    if (y == distances->nLignes() - 1) {
        cut[y] = x;
        return true;
    }

    if (buildBestCut(distances, x, y+1, cost, cut)) {
        cut[y] = x;
        return true;
    }
    if (x > 0)
    if (buildBestCut(distances, x-1, y+1, cost, cut)) {
        cut[y] = x;
        return true;
    }
    if (x < distances->nColonnes() - 1)
    if (buildBestCut(distances, x+1, y+1, cost, cut)) {
        cut[y] = x;
        return true;
    }

    return false;
}

RaccordeurRecursifNaif::~RaccordeurRecursifNaif()
{
    // pas de ressources a liberer
}
