#include <sstream>
#include "chargementCSV.h"
#include "semestre.h"
#include "maquette.h"
#include "ueSimple.h"
#include "ueComposee.h"
#include "ueAChoix.h"
#include "ecue.h"

const char SEPARATEUR{';'};

const int COLONNE_NOM_FORMATION{1};
const int COLONNE_TYPE{0};
const int COLONNE_SEMESTRE{1};
const int COLONNE_CODE{2};
const int COLONNE_INTITULE{3};
const int COLONNE_ECTS{4};
const int COLONNE_COEFFICIENT{5};
const int COLONNE_CI{6};
const int COLONNE_CM{7};
const int COLONNE_TD{8};
const int COLONNE_TP{9};
const int COLONNE_UE_PARENTE{10};

chargementCSV::chargementCSV(std::istream& ist):
    d_ist{ist}
{}
maquette chargementCSV::charger()
{
    std::string ligne;

    // Première ligne : FORMATION;nom de la formation
    lireLigneSuivante(ligne);
    std::string nomFormation = colonne(ligne, COLONNE_NOM_FORMATION);
    maquette m{nomFormation};
    // Deuxième ligne : les titres des colonnes, on les saute.
    lireLigneSuivante(ligne);

    // Lignes suivantes : les UE, jusqu'à la fin du fichier.
    lireLigneSuivante(ligne);
    while (!ligne.empty())
    {
        int numeroSemestre = std::stoi(colonne(ligne, COLONNE_SEMESTRE));
        m.ajouterUE(numeroSemestre, lireUE(ligne));
    }
    return m;
}
void chargementCSV::lireLigneSuivante(std::string& ligne)
{
    if (!std::getline(d_ist, ligne))
    {
        ligne = "";
    }
}

std::string chargementCSV::colonne(const std::string& ligne, int numeroColonne) const
{
    // On met la ligne dans un flot pour pouvoir la lire case par case avec getline, comme un fichier.
    std::istringstream flotLigne{ligne};
    std::string valeur;
    for (int i = 0; i <= numeroColonne; ++i)
    {
        valeur = "";
        // Lit la case suivante : tout ce qui est avant le prochain ';'.
        std::getline(flotLigne, valeur, SEPARATEUR);
    }
    return valeur;
}
std::unique_ptr<ue> chargementCSV::lireUE(std::string& ligne)
{
    std::string type = colonne(ligne, COLONNE_TYPE);
    std::string code = colonne(ligne, COLONNE_CODE);
    std::string intitule = colonne(ligne, COLONNE_INTITULE);
    int ects = std::stoi(colonne(ligne, COLONNE_ECTS));  //transforme  le nombre de ects en entier
    double coefficient = std::stod(colonne(ligne, COLONNE_COEFFICIENT));

    if (type == "UE_COMPOSEE")
    {
        auto nouvelleUE = std::make_unique<ueComposee>(code, intitule, ects, coefficient);
        lireLigneSuivante(ligne);
        while (!ligne.empty() && colonne(ligne, COLONNE_UE_PARENTE) == code)
        {
            nouvelleUE->ajouterMatiere(lireECUE(ligne));
        }
        return nouvelleUE;
    }
    if (type == "UE_CHOIX")
    {
        auto nouvelleUE = std::make_unique<ueAChoix>(code, intitule, ects, coefficient);
        lireLigneSuivante(ligne);
        while (!ligne.empty() && colonne(ligne, COLONNE_UE_PARENTE) == code)
        {
            nouvelleUE->ajouterChoix(lireUE(ligne));
        }
        return nouvelleUE;
    }
    auto nouvelleUE = std::make_unique<ueSimple>(code, intitule, ects, coefficient, lireHeures(ligne));
    lireLigneSuivante(ligne);
    return nouvelleUE;
}
ecue chargementCSV::lireECUE(std::string& ligne)
{
    ecue nouvelleMatiere{colonne(ligne, COLONNE_INTITULE),
                         std::stod(colonne(ligne, COLONNE_COEFFICIENT)),
                         lireHeures(ligne)};
    lireLigneSuivante(ligne);
    return nouvelleMatiere;
}
volumeHoraire chargementCSV::lireHeures(const std::string& ligne) const
{
    return volumeHoraire{std::stoi(colonne(ligne, COLONNE_CI)),
                         std::stoi(colonne(ligne, COLONNE_CM)),
                         std::stoi(colonne(ligne, COLONNE_TD)),
                         std::stoi(colonne(ligne, COLONNE_TP))};
}
