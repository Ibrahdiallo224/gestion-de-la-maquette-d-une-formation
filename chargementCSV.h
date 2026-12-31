#ifndef CHARGEMENTCSV_H
#define CHARGEMENTCSV_H

#include <istream>
#include <memory>
#include <string>
#include "chargementMaquette.h"

class ue;
class ecue;
class volumeHoraire;

/**
 * Chargement d'une maquette depuis un flot au format CSV (séparateur ;),
 * le même format que celui écrit par sauvegardeCSV.
 */
class chargementCSV : public chargementMaquette
{
    public:
    chargementCSV(std::istream& ist);

    // Lit tout le flot et renvoie la maquette reconstruite.
    maquette charger() override;

    private:
    std::istream& d_ist;   // flot dans lequel on lit

    // Met dans ligne la ligne suivante du flot (ligne vide à la fin du flot).
    void lireLigneSuivante(std::string& ligne);
    // Renvoie la valeur de la colonne numeroColonne d'une ligne (0 = première colonne).
    std::string colonne(const std::string& ligne, int numeroColonne) const;
    // Crée l'UE décrite par ligne, avec ses matières ou ses options.
    std::unique_ptr<ue> lireUE(std::string& ligne);
    // Crée la matière décrite par ligne.
    ecue lireECUE(std::string& ligne);
    // Crée le volume horaire à partir des colonnes CI, CM, TD et TP de ligne.
    volumeHoraire lireHeures(const std::string& ligne) const;
};

#endif // CHARGEMENTCSV_H
