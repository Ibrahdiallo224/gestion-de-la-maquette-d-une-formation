#include "afficheur.h"

afficheur::afficheur(std::ostream& sortie) : d_sortie{sortie}
{}

std::ostream& afficheur::sortie() const
{
    return d_sortie;
}
