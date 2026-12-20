#ifndef UEACHOIX_H
#define UEACHOIX_H

#include <memory>
#include <vector>
#include "ue.h"

/**
 * UE à choix : regroupe plusieurs UE (simples, composées, voire à choix)
 * parmi lesquelles l'étudiant en choisit une.
 *
 * - Toutes les UE contenues ont le même nombre d'ECTS que l'UE à choix.
 * - Les heures de l'UE à choix sont, type par type, le maximum des heures
 *   des UE qu'elle contient.
 */
class ueAChoix : public ue
{
    public:
    ueAChoix(const std::string& code, const std::string& intitule, int ects, double coefficient);

    // Ajoute une UE au choix (l'UE à choix en devient propriétaire).
    // Précondition : l'UE ajoutée a le même nombre d'ECTS que l'UE à choix.
    void ajouterChoix(std::unique_ptr<ue> choix);

    int nombreDeChoix() const;
    const ue& choix(int indice) const;

    // Maximum par type des heures des UE contenues (0 partout si aucune UE).
    volumeHoraire heures() const override;
    void accepter(visiteurUE& v) const override;

    private:
    std::vector<std::unique_ptr<ue>> d_choix;
};



#endif // UEACHOIX_H
