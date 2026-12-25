#include "ueAChoix.h"
#include <cassert>
#include "visiteurUE.h"

ueAChoix::ueAChoix(const std::string& code, const std::string& intitule, int ects, double coefficient):
    ue{code, intitule, ects, coefficient}
{}

void ueAChoix::ajouterChoix(std::unique_ptr<ue> choix)
{
    //Vérifie si l'UE est conforme et existe avant de l'ajouter
    assert(choix != nullptr && choix->ects() == ects());
    d_choix.push_back(std::move(choix));
}

int ueAChoix::nombreDeChoix() const
{
    return static_cast<int>(d_choix.size());
}

const ue& ueAChoix::choix(int indice) const
{
    assert(indice >= 0 && indice < nombreDeChoix()); //vérifie si l'indice est valide
    return *d_choix[indice];
}

volumeHoraire ueAChoix::heures() const
{
    volumeHoraire resultat{};
    for (const auto& u : d_choix)
        resultat = resultat.maximumParType(u->heures());
    return resultat;
}
void ueAChoix::accepter(visiteurUE& v) const
{
    v.visiterUEAChoix(*this);
}
