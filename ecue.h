#ifndef ECUE_H
#define ECUE_H

#include <string>

#include "volumeHoraire.h"
using namespace std;

// ECUE : Élément Constitutif d'Unité d'Enseignement.
// C'est une matière qui fait partie d'une ueComposee.
class ecue
{
public:
    // Construit une ECUE à partir de son intitulé, de son coefficient
    // et de son volume horaire.
    ecue(const string& intitule, double coefficient, const volumeHoraire& volume);

    // Intitulé de la matière.
    const std::string& intitule() const;

    // Coefficient de la matière.
    double coefficient() const;

    // Volume horaire de la matière.

    volumeHoraire volumeHoraireEcue() const;

private:
    string d_intitule;
    double d_coefficient;
    volumeHoraire d_volumeHoraire;
};

#endif // ECUE_H
