#include "permuteur.h"
#include <stdlib.h>

Permuteur::Permuteur(int max): max(max), i_perm(0) {
    this->perm = new int[max];
    this->indices = new int[max];
    for (int i = 0; i < max; i++) indices[i] = i;
}
Permuteur::~Permuteur() {
    delete this->perm;
    delete this->indices;
}

int Permuteur::suivant() {
    int index = random() % (max - i_perm); // we choose the next index at which to pick the next value in this->indices
    int result = indices[index]; // we read the value at this index
    indices[index] = indices[max - i_perm - 1]; // we swap the read value with the last unread value of this->indices (for future calls)
    indices[max - i_perm - 1] = result;
    perm[i_perm] = result; // we put the read value in the current permutation (useless as we never read it)
    i_perm = (i_perm + 1) % max; // we increase the permutation counter (and put it back to 0 if max is reached)
    return result;
}
