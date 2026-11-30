#include "ecue.h"
using namespace std;

ecue::ecue(const string& intitule, double coefficient, const ::volumeHoraire& volume)
    : d_intitule(intitule), d_coefficient(coefficient), d_volumeHoraire(volume)
{
}

const string& ecue::intitule() const
{
    return d_intitule;
}

double ecue::coefficient() const
{
    return d_coefficient;
}

volumeHoraire ecue::volumeHoraireEcue() const
{
    return d_volumeHoraire;
}
