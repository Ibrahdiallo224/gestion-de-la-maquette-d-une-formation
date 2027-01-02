#include <memory>
#include <sstream>
#include <string>
#include "doctest.h"
#include "afficheurHTML.h"
#include "maquette.h"
#include "semestre.h"
#include "ueSimple.h"
#include "ueComposee.h"
#include "ueAChoix.h"
#include "ecue.h"


// Les valeurs et les fonctions d'aide sont dans un espace de noms anonyme pour rester propres à ce fichier de test.
namespace
{
    // Numéros des deux semestres d'une maquette.
    int premierSemestre{1};
    int deuxiemeSemestre{2};

    // Valeurs utilisées par les tests qui n'ont pas besoin de valeurs particulières.
    std::string formationCommune{"Licence"};
    int ectsCommun{3};
    double coefficientCommun{1.0};

    // Renvoie la page HTML produite par l'afficheur pour une maquette.
    std::string pageHTML(const maquette& m)
    {
        std::ostringstream flux;
        afficheurHTML afficheur_html{flux};
        afficheur_html.afficher(m);
        return flux.str();
    }

    // Indique si un morceau de texte apparait dans un texte.
    bool contient(const std::string& texte, const std::string& morceau)
    {
        return texte.find(morceau) != std::string::npos;
    }

    // Compte le nombre de fois où un morceau de texte apparait dans un texte.
    int compter(const std::string& texte, const std::string& morceau)
    {
        int nombre = 0;
        std::string::size_type position = texte.find(morceau);
        while (position != std::string::npos)
        {
            ++nombre;
            position = texte.find(morceau, position + morceau.size());
        }
        return nombre;
    }

    // Renvoie le texte d'une ligne du tableau, depuis son début jusqu'à sa fin.
    std::string extraireLigne(const std::string& page, const std::string& debutLigne)
    {
        std::string finLigne{"</tr>"};
        std::string::size_type debut = page.find(debutLigne);
        REQUIRE(debut != std::string::npos);
        return page.substr(debut, page.find(finLigne, debut) - debut);
    }

    // Renvoie la fin d'une balise ouvrante, le contenu et la balise de fermeture d'une cellule.
    std::string cellule(const std::string& contenu)
    {
        std::string finBaliseOuvrante{">"};
        std::string finCellule{"</td>"};
        return finBaliseOuvrante + contenu + finCellule;
    }

    // Renvoie une cellule d'une colonne de nombres telle qu'elle est écrite dans la page.
    std::string celluleNombre(const std::string& contenu)
    {
        std::string debutCellule{"<td class=\"nombre\">"};
        std::string finCellule{"</td>"};
        return debutCellule + contenu + finCellule;
    }

    // Écrit un entier sous forme de texte.
    std::string enTexte(int nombre)
    {
        std::ostringstream flux;
        flux << nombre;
        return flux.str();
    }
}


TEST_CASE("La page HTML contient la formation et les deux semestres")
{
    std::string formation{"Licence MIAGE"};
    std::string debutDocument{"<!DOCTYPE html>"};
    std::string debutTableau{"<table>"};
    std::string titrePremierSemestre{"Semestre 1</td>"};
    std::string titreDeuxiemeSemestre{"Semestre 2</td>"};
    maquette m{formation};

    std::string page = pageHTML(m);

    REQUIRE(contient(page, debutDocument));
    REQUIRE(contient(page, debutTableau));
    REQUIRE(contient(page, cellule(formation)));
    REQUIRE(contient(page, titrePremierSemestre));
    REQUIRE(contient(page, titreDeuxiemeSemestre));
}

TEST_CASE("Une UE simple est affichee avec ses informations")
{
    std::string code{"INF1"};
    std::string intitule{"Programmation"};
    int ects{6};
    double coefficient{6.5};
    // Le coefficient s'écrit avec une virgule, comme dans l'exemple du sujet.
    std::string coefficientAttendu{"6,5"};
    int heuresCI{4};
    int heuresCM{20};
    int heuresTD{0};
    int heuresTP{12};
    volumeHoraire heures{heuresCI, heuresCM, heuresTD, heuresTP};
    maquette m{formationCommune};
    m.ajouterUE(premierSemestre, std::make_unique<ueSimple>(code, intitule, ects, coefficient, heures));

    std::string page = pageHTML(m);

    REQUIRE(contient(page, cellule(code)));
    REQUIRE(contient(page, cellule(intitule)));
    REQUIRE(contient(page, cellule(coefficientAttendu)));
    REQUIRE(contient(page, celluleNombre(enTexte(heuresCI))));
    REQUIRE(contient(page, celluleNombre(enTexte(heuresCM))));
    REQUIRE(contient(page, celluleNombre(enTexte(heuresTP))));
}

TEST_CASE("Les heures nulles sont laissees vides")
{
    std::string code{"STG"};
    std::string intitule{"Stage"};
    int ects{7};
    double coefficient{6.0};
    volumeHoraire aucuneHeure{};
    std::string debutLigneUE{"<tr class=\"ue\">"};
    std::string contenuVide{""};
    std::string zeroHeure{"0"};
    maquette m{formationCommune};
    m.ajouterUE(premierSemestre, std::make_unique<ueSimple>(code, intitule, ects, coefficient, aucuneHeure));

    std::string page = pageHTML(m);

    // Seule la ligne de l'UE est examinée, car le total d'ECTS d'un semestre vide vaut 0.
    std::string ligneUE = extraireLigne(page, debutLigneUE);
    REQUIRE(contient(ligneUE, celluleNombre(contenuVide)));
    REQUIRE_FALSE(contient(ligneUE, cellule(zeroHeure)));
}

TEST_CASE("Une UE composee est affichee avec ses matieres")
{
    std::string code{"DEV"};
    std::string intitule{"Developpement"};
    int ects{8};
    double coefficient{10.0};
    double coefficientMatiere{1.0};
    std::string debutLigneMatiere{"<tr class=\"ecue\">"};
    int matieresAttendues{2};

    std::string intituleReseaux{"Reseaux"};
    int heuresCIReseaux{1};
    int heuresCMReseaux{9};
    int heuresTDReseaux{5};
    int heuresTPReseaux{0};
    volumeHoraire heuresReseaux{heuresCIReseaux, heuresCMReseaux, heuresTDReseaux, heuresTPReseaux};

    std::string intituleJava{"Java"};
    int heuresCIJava{2};
    int heuresCMJava{10};
    int heuresTDJava{0};
    int heuresTPJava{10};
    volumeHoraire heuresJava{heuresCIJava, heuresCMJava, heuresTDJava, heuresTPJava};

    // Les heures de l'UE sont la somme de celles de ses matières.
    int heuresCIAttendues{3};
    int heuresCMAttendues{19};

    maquette m{formationCommune};
    auto ue_compose = std::make_unique<ueComposee>(code, intitule, ects, coefficient);
    ue_compose->ajouterMatiere(ecue{intituleReseaux, coefficientMatiere, heuresReseaux});
    ue_compose->ajouterMatiere(ecue{intituleJava, coefficientMatiere, heuresJava});
    m.ajouterUE(deuxiemeSemestre, std::move(ue_compose));

    std::string page = pageHTML(m);

    REQUIRE_EQ(compter(page, debutLigneMatiere), matieresAttendues);
    REQUIRE(contient(page, cellule(intituleReseaux)));
    REQUIRE(contient(page, cellule(intituleJava)));
    REQUIRE(contient(page, celluleNombre(enTexte(heuresCMAttendues))));
    REQUIRE(contient(page, celluleNombre(enTexte(heuresCIAttendues))));
}

TEST_CASE("Une UE a choix separe ses UE par une ligne OU")
{
    std::string codeChoix{"LV2"};
    std::string intituleChoix{"Langue"};
    std::string mentionChoix{"Au choix :"};
    std::string intituleSeparateur{"OU"};
    // Trois UE sont proposées, donc deux séparateurs.
    int separateursAttendus{2};
    int heuresCILangue{0};
    int heuresCMLangue{0};
    int heuresTDLangue{20};
    int heuresTPLangue{0};
    volumeHoraire heuresLangue{heuresCILangue, heuresCMLangue, heuresTDLangue, heuresTPLangue};

    std::string codeAllemand{"ALL"};
    std::string intituleAllemand{"Allemand"};
    std::string codeEspagnol{"ESP"};
    std::string intituleEspagnol{"Espagnol"};
    std::string codeItalien{"ITA"};
    std::string intituleItalien{"Italien"};

    maquette m{formationCommune};
    auto ue_choix = std::make_unique<ueAChoix>(codeChoix, intituleChoix, ectsCommun, coefficientCommun);
    ue_choix->ajouterChoix(std::make_unique<ueSimple>(codeAllemand, intituleAllemand, ectsCommun, coefficientCommun, heuresLangue));
    ue_choix->ajouterChoix(std::make_unique<ueSimple>(codeEspagnol, intituleEspagnol, ectsCommun, coefficientCommun, heuresLangue));
    ue_choix->ajouterChoix(std::make_unique<ueSimple>(codeItalien, intituleItalien, ectsCommun, coefficientCommun, heuresLangue));
    m.ajouterUE(premierSemestre, std::move(ue_choix));

    std::string page = pageHTML(m);

    REQUIRE_EQ(compter(page, cellule(intituleSeparateur)), separateursAttendus);
    REQUIRE(contient(page, mentionChoix));
    REQUIRE(contient(page, cellule(intituleAllemand)));
    REQUIRE(contient(page, cellule(intituleEspagnol)));
    REQUIRE(contient(page, cellule(intituleItalien)));
}

TEST_CASE("La ligne de totaux additionne les ECTS et les heures du semestre")
{
    std::string codeA{"A"};
    std::string intituleA{"UE A"};
    int ectsA{3};
    int heuresCIA{3};
    int heuresCMA{10};
    int heuresTDA{0};
    int heuresTPA{0};
    volumeHoraire heuresA{heuresCIA, heuresCMA, heuresTDA, heuresTPA};

    std::string codeB{"B"};
    std::string intituleB{"UE B"};
    int ectsB{5};
    int heuresCIB{2};
    int heuresCMB{15};
    int heuresTDB{0};
    int heuresTPB{0};
    volumeHoraire heuresB{heuresCIB, heuresCMB, heuresTDB, heuresTPB};

    std::string debutLigneTotal{"<tr class=\"total\">"};
    int totalHeuresCIAttendu{5};
    int totalHeuresCMAttendu{25};
    int totalEctsAttendu{8};

    maquette m{formationCommune};
    m.ajouterUE(premierSemestre, std::make_unique<ueSimple>(codeA, intituleA, ectsA, coefficientCommun, heuresA));
    m.ajouterUE(premierSemestre, std::make_unique<ueSimple>(codeB, intituleB, ectsB, coefficientCommun, heuresB));

    std::string page = pageHTML(m);

    std::string ligneTotal = extraireLigne(page, debutLigneTotal);
    REQUIRE(contient(ligneTotal, cellule(enTexte(totalHeuresCIAttendu))));
    REQUIRE(contient(ligneTotal, cellule(enTexte(totalHeuresCMAttendu))));
    REQUIRE(contient(ligneTotal, cellule(enTexte(totalEctsAttendu))));
}

TEST_CASE("Les caracteres speciaux de HTML sont echappes")
{
    std::string code{"RD"};
    std::string intitule{"R&D <test>"};
    std::string intituleAttendu{"R&amp;D &lt;test&gt;"};
    volumeHoraire aucuneHeure{};
    maquette m{formationCommune};
    m.ajouterUE(premierSemestre, std::make_unique<ueSimple>(code, intitule, ectsCommun, coefficientCommun, aucuneHeure));

    std::string page = pageHTML(m);

    REQUIRE(contient(page, cellule(intituleAttendu)));
    REQUIRE_FALSE(contient(page, intitule));
}

TEST_CASE("Les UE proposees dans une UE a choix sont reperees pour etre affichees en gris")
{
    std::string codeChoix{"LV2"};
    std::string intituleChoix{"Langue"};
    std::string codeAllemand{"ALL"};
    std::string intituleAllemand{"Allemand"};
    std::string codeEspagnol{"ESP"};
    std::string intituleEspagnol{"Espagnol"};
    std::string codeStage{"STG"};
    std::string intituleStage{"Stage"};
    volumeHoraire aucuneHeure{};

    std::string ligneUEDansChoix{"<tr class=\"ue dansChoix\">"};
    std::string ligneUEHorsChoix{"<tr class=\"ue\">"};
    // Les deux UE proposées sont marquées, alors que l'UE à choix et le stage ne le sont pas.
    int uesDansChoixAttendues{2};
    int uesHorsChoixAttendues{2};

    maquette m{formationCommune};
    auto ue_choix = std::make_unique<ueAChoix>(codeChoix, intituleChoix, ectsCommun, coefficientCommun);
    ue_choix->ajouterChoix(std::make_unique<ueSimple>(codeAllemand, intituleAllemand, ectsCommun, coefficientCommun, aucuneHeure));
    ue_choix->ajouterChoix(std::make_unique<ueSimple>(codeEspagnol, intituleEspagnol, ectsCommun, coefficientCommun, aucuneHeure));
    m.ajouterUE(premierSemestre, std::move(ue_choix));
    m.ajouterUE(premierSemestre, std::make_unique<ueSimple>(codeStage, intituleStage, ectsCommun, coefficientCommun, aucuneHeure));

    std::string page = pageHTML(m);

    REQUIRE_EQ(compter(page, ligneUEDansChoix), uesDansChoixAttendues);
    REQUIRE_EQ(compter(page, ligneUEHorsChoix), uesHorsChoixAttendues);
}
