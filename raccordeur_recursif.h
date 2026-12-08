#ifndef _RACCORDEUR_RECURSIF_H
#define	_RACCORDEUR_RECURSIF_H

#include "raccordeur.h"

/*!
 * Raccordeur recursif : il calcule la coupe optimale et calcule le cout du raccord comme
 * etant la somme des distances sur la coupe.
 *
 * Cette classe est une classe concrete et derive/implemente le concept de
 * Raccordeur (\see{Raccordeur}).
 */
class RaccordeurRecursif : public Raccordeur {

    /*!
     * le calcul du raccord (\see{Raccordeur#calculerRaccord}).
     */
    virtual int calculerRaccord(MatInt2* distances, int* coupe);

    virtual int computeBestCut(MatInt2* distances, MatInt2& costMatrix, int x, int y);

    virtual void buildBestCut(MatInt2& costMatrix, int x, int y, int* coupe);

    virtual ~RaccordeurRecursif(); // destructeur

private:
};

#endif	/* _RACCORDEUR_RECURSIF_H */

