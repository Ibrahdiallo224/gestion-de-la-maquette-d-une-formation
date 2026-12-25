#include "ueComposee.h"
#include "visiteurUE.h"
#include <cassert>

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

    volumeHoraire total{0};

    for (const ecue& matiere : d_matieres)
    {
        total=total+matiere.heures();
    }

    return total;
}
void ueComposee::accepter(visiteurUE& v) const
{
    v.visiterUEComposee(*this);
}

int ueComposee::nombreDeMatieres() const
{
    return static_cast<int>(d_matieres.size());
}

const ecue& ueComposee::matiere(int indice) const
{
    assert(indice >= 0 && indice < nombreDeMatieres());
    return d_matieres[indice];
}
