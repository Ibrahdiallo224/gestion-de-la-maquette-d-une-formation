#include "ueComposee.h"

ueComposee::ueComposee(const std::string& code, const std::string& intitule, int ects, double coefficient)
    : ue(code, intitule, ects, coefficient)
{
}

void ueComposee::ajouterMatiere(const ecue& matiere)
{
    d_matieres.push_back(matiere);
}

volumeHoraire ueComposee::heures() const
{
    // On part d'un volume horaire nul, puis on additionne celui de chaque matière.
    volumeHoraire total;

    for (const ecue& matiere : d_matieres)
    {
        total = total + matiere.volumeHoraireEcue();
    }

    return total;
}
