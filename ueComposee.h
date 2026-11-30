#ifndef UECOMPOSEE_H
#define UECOMPOSEE_H

#include <string>
#include <vector>
#include "ue.h"

 #include "ueComposee.h"
#include "ecue.h"
#include "volumeHoraire.h"

// Une UE composée de plusieurs matières (ECUE).
// Son volume horaire est la somme des volumes horaires de ses matières.
class ueComposee : public ue
{
public:
    // Construit une UE composée (sans matière au départ).
    ueComposee(const std::string& code, const std::string& intitule, int ects, double coefficient);

    // Ajoute une matière à l'UE.
    void ajouterMatiere(const ecue& matiere);

    // Somme des volumes horaires de toutes les matières.
    volumeHoraire heures() const override;

private:
    std::vector<ecue> d_matieres;
};

#endif // UECOMPOSEE_H
