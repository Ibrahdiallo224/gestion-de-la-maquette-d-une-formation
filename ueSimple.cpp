#include "ueSimple.h"

ueSimple::ueSimple(const std::string& code, const std::string& intitule,
                   int ects, double coefficient, const volumeHoraire& heures) :
    ue{code, intitule, ects, coefficient}, d_volumeHoraire{heures}
{}

volumeHoraire ueSimple::heures() const
{
    return d_volumeHoraire;
}
