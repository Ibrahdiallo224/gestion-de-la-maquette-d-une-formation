#ifndef UECOMPOSEE_H
#define UECOMPOSEE_H

#include <string>
#include <vector>
#include "ue.h"
#include "ecue.h"
#include "volumeHoraire.h"
#include "visiteurUE.h"


class ueComposee : public ue
{
public:

    ueComposee(const std::string& code, const std::string& intitule, int ects, double coefficient);

    void ajouterMatiere(const ecue& matiere);
    int nombreDeMatieres() const;
    const ecue& matiere(int indice) const;

    // Somme des volumes horaires de toutes les matières
    volumeHoraire heures() const override;
    void accepter(visiteurUE& v) const override;

private:
    std::vector<ecue> d_matieres;
};

#endif
