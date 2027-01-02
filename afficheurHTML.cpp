#include "afficheurHTML.h"
#include <algorithm>
#include <sstream>
#include "maquette.h"
#include "semestre.h"
#include "ue.h"
#include "ueSimple.h"
#include "ueComposee.h"
#include "ueAChoix.h"
#include "ecue.h"

namespace
{
    const int NOMBRE_COLONNES = 8;     // code, intitulé, CI, CM, TD, TP, coefficient, ECTS
    const int MARGE_DE_BASE = 6;       // en pixels
    const int PAS_DE_RETRAIT = 20;     // en pixels, par niveau

    // Style de la page, reprenant l'exemple du sujet (fond orangé des en-têtes).
    const char* const STYLE =
        "body { font-family: Arial, Helvetica, sans-serif; font-size: 13px; }\n"
        "table { border-collapse: collapse; border: 2px solid #000; width: 810px; margin: 20px auto; }\n"
        "td, th { padding: 3px 6px; border-left: 1px solid #000; border-right: 1px solid #000; }\n"
        "col.code { width: 90px; } col.intitule { width: 310px; }\n"
        "col.heures { width: 50px; } col.nombre { width: 55px; }\n"
        "tr.titre td { border: 1px solid #000; font-size: 15px; }\n"
        "td.formation { text-align: center; font-weight: bold; }\n"
        "td.nomFormation { text-align: center; font-weight: bold; background: #ffcc99; }\n"
        "tr.semestre td { text-align: center; font-weight: bold; font-size: 15px; border: 1px solid #000; }\n"
        "tr.entete th { background: #ffcc99; font-weight: bold; border: 1px solid #000; }\n"
        "tr.ue td { border-top: 1px solid #000; font-size: 14px; }\n"
        "tr.ue td.intitule, tr.ue td.coefficient, tr.ue td.ects { font-weight: bold; }\n"
        "tr.dansChoix td { background: #e6e6e6; }\n"
        "tr.ue.dansChoix td { font-weight: normal; }\n"
        "tr.ecue td, tr.choix td, tr.ou td { font-size: 12px; }\n"
        "tr.choix td, tr.ou td { border-top: 1px solid #000; }\n"
        "tr.choix td.intitule { font-style: italic; }\n"
        "tr.total td { background: #ffcc99; font-weight: bold; border: 1px solid #000; }\n"
        "td.nombre { text-align: center; }\n"
        "td:nth-child(n+3):nth-child(-n+7) { font-size: 13px; }\n";  // heures CI, CM, TD, TP et coefficient : même taille partout

    // Remplace les caractères qui ont un sens en HTML (&, <, > et ") par leur code,
// pour que le texte s'affiche tel quel au lieu d'être pris pour du HTML.
    std::string echapper(const std::string& texte)
    {
        std::string resultat;
        for (char c : texte)
        {
            switch (c)
            {
                case '&': resultat += "&amp;"; break;
                case '<': resultat += "&lt;"; break;
                case '>': resultat += "&gt;"; break;
                case '"': resultat += "&quot;"; break;
                default: resultat += c;
            }
        }
        return resultat;
    }

    // Écrit un coefficient avec une virgule (6,5 et non 6.5), comme dans l'exemple.
    std::string formaterCoefficient(double coefficient)
    {
        std::ostringstream flux;
        flux << coefficient;
        std::string texte = flux.str();
        std::replace(texte.begin(), texte.end(), '.', ',');
        return texte;
    }
}


// Construit un afficheur qui écrit la page HTML dans le flot donné.
afficheurHTML::afficheurHTML(std::ostream& sortie) :
    d_sortie{sortie}, d_profondeur{0}
{}

// Écrit la page complète : en-tête HTML, puis un seul tableau contenant la
// ligne de la formation et les deux semestres, puis la fin de la page.
void afficheurHTML::afficher(const maquette& m)
{
    d_profondeur = 0;
    ecrireEntetePage(m.formation());

    d_sortie << "<table>\n"
             << "<colgroup><col class=\"code\"><col class=\"intitule\">"
             << "<col class=\"heures\"><col class=\"heures\"><col class=\"heures\"><col class=\"heures\">"
             << "<col class=\"nombre\"><col class=\"nombre\"></colgroup>\n";

    ecrireTitreFormation(m.formation());
    for (int numero = 1; numero <= 2; ++numero)
        ecrireSemestre(m.semestreNumero(numero));

    d_sortie << "</table>\n</body>\n</html>\n";
}

// UE simple : une seule ligne, avec son code, son intitulé, ses heures,
// son coefficient et ses ECTS.
void afficheurHTML::visiterUESimple(const ueSimple& u)
{
    ecrireLigneUE(u);
}

// UE composée : la ligne de l'UE (heures = somme des matières), suivie d'une
// ligne par matière avec son intitulé, ses heures et son coefficient.
void afficheurHTML::visiterUEComposee(const ueComposee& u)
{
    ecrireLigneUE(u);

    // Une ligne par matière : intitulé, heures et coefficient de la matière.
    for (int i = 0; i < u.nombreDeMatieres(); ++i)
    {
        const ecue& matiere = u.matiere(i);
        d_sortie << "<tr class=\"ecue" << classeDansChoix() << "\"><td class=\"code\"></td>"
                 << "<td class=\"intitule\"" << retrait(d_profondeur + 1) << ">"
                 << echapper(matiere.intitule()) << "</td>";
        ecrireHeures(matiere.heures());
        d_sortie << "<td class=\"nombre coefficient\">" << formaterCoefficient(matiere.coefficient()) << "</td>"
                 << "<td class=\"nombre\"></td></tr>\n";
    }
}

// UE à choix : la ligne de l'UE (heures = maximum par type), la mention
// « Au choix : », puis chaque UE proposée (décalée) séparée par une ligne « OU ».
void afficheurHTML::visiterUEAChoix(const ueAChoix& u)
{
    ecrireLigneUE(u);

    // Cellules vides plutôt que colspan : les traits verticaux du tableau restent continus.
    d_sortie << "<tr class=\"choix\"><td class=\"code\"></td>"
             << "<td class=\"intitule\"" << retrait(d_profondeur + 1) << ">Au choix :</td>";
    ecrireHeures(volumeHoraire{});
    d_sortie << "<td class=\"nombre\"></td><td class=\"nombre\"></td></tr>\n";

    // Les UE proposées sont décalées d'un niveau (d_profondeur) et séparées par une ligne « OU ».
    ++d_profondeur;
    for (int i = 0; i < u.nombreDeChoix(); ++i)
    {
        if (i > 0)
        {
            d_sortie << "<tr class=\"ou\"><td class=\"code\"></td>"
                     << "<td class=\"intitule\"" << retrait(d_profondeur) << ">OU</td>";
            ecrireHeures(volumeHoraire{});
            d_sortie << "<td class=\"nombre\">ou</td><td class=\"nombre\"></td></tr>\n";
        }
        u.choix(i).accepter(*this);
    }
    --d_profondeur;
}

// Écrit le début de la page : doctype, titre, style et ouverture du <body>.
void afficheurHTML::ecrireEntetePage(const std::string& formation)
{
    d_sortie << "<!DOCTYPE html>\n"
             << "<html lang=\"fr\">\n<head>\n"
             << "<meta charset=\"UTF-8\">\n"
             << "<title>" << echapper(formation) << "</title>\n"
             << "<style>\n" << STYLE << "</style>\n"
             << "</head>\n<body>\n";
}

// Écrit la première ligne du tableau : « Formation » suivi du nom de la formation.
void afficheurHTML::ecrireTitreFormation(const std::string& formation)
{
    d_sortie << "<tr class=\"titre\"><td class=\"formation\">Formation</td>"
             << "<td class=\"nomFormation\" colspan=\"" << NOMBRE_COLONNES - 1 << "\">"
             << echapper(formation) << "</td></tr>\n";
}

// Écrit un semestre : son titre, la ligne des colonnes, toutes ses UE
// (chacune se présente au visiteur via accepter), puis la ligne de totaux.
void afficheurHTML::ecrireSemestre(const semestre& s)
{
    d_sortie << "<tr class=\"semestre\"><td colspan=\"" << NOMBRE_COLONNES << "\">Semestre "
             << s.numero() << "</td></tr>\n";

    d_sortie << "<tr class=\"entete\"><th>Code UE ou<br>ECUE</th>"
             << "<th>Intitulé précis de l'UE / ECUE</th>"
             << "<th>Heures<br>CI</th><th>Heures<br>CM</th><th>Heures<br>TD</th><th>Heures<br>TP</th>"
             << "<th>Coeff.</th><th>ECTS</th></tr>\n";

    for (int i = 0; i < s.nombreUE(); ++i)
        s.ueNumero(i).accepter(*this);

    ecrireLigneTotaux(s);
}

// Écrit la ligne d'une UE (tous types) : code, intitulé, heures CM/TD/TP,
// coefficient et ECTS.
void afficheurHTML::ecrireLigneUE(const ue& u)
{
    d_sortie << "<tr class=\"ue" << classeDansChoix() << "\"><td class=\"code\">" << echapper(u.code()) << "</td>"
             << "<td class=\"intitule\"" << retrait(d_profondeur) << ">" << echapper(u.intitule()) << "</td>";
    ecrireHeures(u.heures());
    d_sortie << "<td class=\"nombre coefficient\">" << formaterCoefficient(u.coefficient()) << "</td>"
             << "<td class=\"nombre ects\">" << u.ects() << "</td></tr>\n";
}

// Écrit les quatre cellules d'heures CI, CM, TD et TP d'un volume horaire,
// chaque type d'heures étant traité de la même façon.
void afficheurHTML::ecrireHeures(const volumeHoraire& heures)
{
    ecrireCelluleHeures(heures.heuresCI());
    ecrireCelluleHeures(heures.heuresCM());
    ecrireCelluleHeures(heures.heuresTD());
    ecrireCelluleHeures(heures.heuresTP());
}

// Écrit une cellule d'heures ; un nombre d'heures nul donne une cellule vide.
void afficheurHTML::ecrireCelluleHeures(int heures)
{
    d_sortie << "<td class=\"nombre\">";
    if (heures != 0)
        d_sortie << heures;
    d_sortie << "</td>";
}

// Écrit la ligne de totaux d'un semestre : heures CM/TD/TP et somme des ECTS.
void afficheurHTML::ecrireLigneTotaux(const semestre& s)
{
    int totalEcts = 0;
    for (int i = 0; i < s.nombreUE(); ++i)
        totalEcts += s.ueNumero(i).ects();

    d_sortie << "<tr class=\"total\"><td></td><td></td>";
    ecrireHeures(s.heures());
    d_sortie << "<td></td><td class=\"nombre\">" << totalEcts << "</td></tr>\n";
}

// Renvoie la classe CSS ajoutée aux lignes des UE proposées dans une UE à choix
// (fond gris, texte non gras), et rien pour les autres lignes.
std::string afficheurHTML::classeDansChoix() const
{
    if (d_profondeur > 0)
        return " dansChoix";
    return "";
}

// Renvoie l'attribut HTML qui décale un intitulé vers la droite :
// plus on est profond dans les UE à choix, plus le décalage est grand.
std::string afficheurHTML::retrait(int niveau) const
{
    int pixels = MARGE_DE_BASE + niveau * PAS_DE_RETRAIT;
    return " style=\"padding-left: " + std::to_string(pixels) + "px\"";
}