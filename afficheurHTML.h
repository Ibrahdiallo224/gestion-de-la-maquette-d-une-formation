#ifndef AFFICHEURHTML_H
#define AFFICHEURHTML_H

#include <ostream>
#include <string>
#include "afficheur.h"
#include "volumeHoraire.h"

class ue;
class semestre;

/**
 * Affiche une maquette sous forme d'une page HTML contenant un tableau
 * (une ligne pour la formation, puis, pour chaque semestre : le titre,
 * les colonnes CI, CM, TD, TP, les UE avec leurs matières, et une ligne de totaux).
 *
 * - Les heures nulles sont laissées vides.
 * - Une UE à choix affiche chacune de ses UE, séparées par une ligne « OU ».
 * - Les UE contenues dans une UE à choix sont décalées vers la droite,
 *   sur fond gris et sans gras.
 */
class afficheurHTML : public afficheur
{
public:
    afficheurHTML(std::ostream& sortie);

    void afficher(const maquette& m) override;

    void visiterUESimple(const ueSimple& u) override;
    void visiterUEComposee(const ueComposee& u) override;
    void visiterUEAChoix(const ueAChoix& u) override;

private:
    void ecrireEntetePage(const std::string& formation);
    void ecrireTitreFormation(const std::string& formation);
    void ecrireSemestre(const semestre& s);
    void ecrireLigneUE(const ue& u);
    void ecrireHeures(const volumeHoraire& heures);
    void ecrireCelluleHeures(int heures);
    void ecrireLigneTotaux(const semestre& s);

    // Décalage de l'intitulé selon la profondeur dans les UE à choix.
    std::string retrait(int niveau) const;

    // Classe CSS des lignes situées dans une UE à choix (fond gris, sans gras).
    std::string classeDansChoix() const;

    std::ostream& d_sortie;

    // Profondeur d'imbrication : nombre d'UE à choix dans lesquelles on se trouve
    // pendant l'affichage (0 en dehors de tout choix, 1 pour une UE proposée dans
    // un choix, 2 si ce choix est lui-même dans un autre choix...).
    // Elle sert à décaler les intitulés vers la droite (voir retrait) et à repérer
    // les UE proposées dans un choix (voir classeDansChoix).
    int d_profondeur;
};

#endif // AFFICHEURHTML_H