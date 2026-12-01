#ifndef _RACCORDEUR_ITERATIF_H
#define	_RACCORDEUR_ITERATIF_H

#include "raccordeur.h"

/*!
 * Raccordeur iteratif : il calcule la coupe optimale et calcule le cout du raccord comme
 * etant la somme des distances sur la coupe.
 *
 * Cette classe est une classe concrete et derive/implemente le concept de
 * Raccordeur (\see{Raccordeur}).
 */
class RaccordeurIteratif : public Raccordeur {

    /*!
     * le calcul du raccord (\see{Raccordeur#calculerRaccord}).
     */
    virtual int calculerRaccord(MatInt2* distances, int* coupe);

    virtual ~RaccordeurIteratif(); // destructeur

private:
};

#endif	/* _RACCORDEUR_ITERATIF_H */

