#ifndef _RACCORDEUR_RECURSIF_NAIF_H
#define	_RACCORDEUR_RECURSIF_NAIF_H

#include "raccordeur.h"

/*!
 * Raccordeur recursif : il calcule la coupe optimale et calcule le cout du raccord comme
 * etant la somme des distances sur la coupe.
 *
 * Cette classe est une classe concrete et derive/implemente le concept de
 * Raccordeur (\see{Raccordeur}).
 */
class RaccordeurRecursifNaif : public Raccordeur {

    /*!
     * le calcul du raccord (\see{Raccordeur#calculerRaccord}).
     */
    virtual int calculerRaccord(MatInt2* distances, int* coupe);

    virtual ~RaccordeurRecursifNaif(); // destructeur

private:
    /// @brief computes the minimal cost for a cut that goes from the top of the distances matrix to the given position
    /// @param distances the distance matrix
    /// @param x the column of the position in the matrix
    /// @param y the row of the position in the matrix
    /// @return the cost of the minimal cut found
    int computeBestCut(MatInt2* distances, int x, int y) const;
    /// @brief builds the minimal a cut that goes from the top of the distances matrix to the given position given the best possible cut cost
    /// @param distances the distance matrix
    /// @param x the column of the position in the matrix
    /// @param y the row of the position in the matrix
    /// @param cost the cost of the best possible cut from this point
    /// @param cut the cut table to fill
    /// @return true if the given cost is achievable
    bool buildBestCut(MatInt2* distances, int x, int y, int cost, int* cut) const;
};

#endif	/* _RACCORDEUR_RECURSIF_NAIF_H */

