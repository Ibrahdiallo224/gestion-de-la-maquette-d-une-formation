#ifndef SAUVEGARDECSV_H
#define SAUVEGARDECSV_H

#include <ostream>
#include <string>
#include "sauvegardeMaquette.h"
class ue;
class volumeHoraire;
/**
 * Sauvegarde d'une maquette au format CSV (séparateur ;).
 * Chaque UE et chaque matière est écrite sur une ligne.
 * La colonne parent indique dans quelle UE un élément est rangé
 * (vide s'il est directement dans le semestre).
 */

class sauvegardeCSV : public sauvegardeMaquette
{
    public:
    sauvegardeCSV(std::ostream& ost);

   /**
        Écrit toute la maquette : la formation, les titres de colonnes,
        puis les UE des deux semestres.
    **/
    void sauvegarder(const maquette& m) override;

    void ecrireDebutLigneUE(const std::string& type, const ue& u); // Écrit les 6 premières colonnes d'une UE : type, semestre, code, intitulé, ECTS, coefficient.
    void ecrireHeures(const volumeHoraire& heures); // Écrit les 4 colonnes d'heures (CI, CM, TD, TP), pour une UE simple ou une ECUE.
    void ecrireHeuresVides();// Écrit les 4 colonnes d'heures vides, pour une UE composée ou à choix (heures calculées).


   /**
        Écrivent dans le CSV la ligne d'une UE, selon son type.
        , et c'est l'UE qui appelle la méthode de son type.

    **/
    void visiterUESimple(const ueSimple& u) override;
    void visiterUEComposee(const ueComposee& u) override;
    void visiterUEAChoix(const ueAChoix& u) override;

    private:
    std::ostream& d_ost;
    int d_numeroSemestre;
    std::string d_codeUEParent ; // code de l'UE qui contient l'élément en cours (colonne parent)
};

#endif // SAUVEGARDECSV_H
