#include <memory>
#include <string>
#include "doctest.h"
#include "ueAChoix.h"
#include "ueSimple.h"
#include "ueComposee.h"
#include "ecue.h"


// Valeurs communes à tous les tests.
int ectsCommun{3};
double coefficientCommun{1.0};


// Vérifie les quatre types d'heures d'un volume horaire.
void verifierHeures(const volumeHoraire& v, const volumeHoraire& attendu)
{
    REQUIRE_EQ(v.heuresCI(), attendu.heuresCI());
    REQUIRE_EQ(v.heuresCM(), attendu.heuresCM());
    REQUIRE_EQ(v.heuresTD(), attendu.heuresTD());
    REQUIRE_EQ(v.heuresTP(), attendu.heuresTP());
}


// Crée une UE simple.
std::unique_ptr<ue> creerUeSimple(const std::string& code, const volumeHoraire& v)
{
    std::string intitule{"Simple " + code};
    return std::make_unique<ueSimple>(code, intitule, ectsCommun, coefficientCommun, v);
}


// Crée une UE composée avec deux matières.
std::unique_ptr<ue> creerUeComposee(const std::string& code, const volumeHoraire& a, const volumeHoraire& b)
{
    std::string intitule{"Composee " + code};
    std::string nomMatiereA{"Matiere A"};
    std::string nomMatiereB{"Matiere B"};
    double coefficientMatiere{1.0};

    auto ue_compose = std::make_unique<ueComposee>(code, intitule, ectsCommun, coefficientCommun);
    ue_compose->ajouterMatiere(ecue{nomMatiereA, coefficientMatiere, a});
    ue_compose->ajouterMatiere(ecue{nomMatiereB, coefficientMatiere, b});
    return ue_compose;
}


TEST_CASE("Le constructeur d'une ue a choix fonctionne correctement")
{
    std::string code{"LANG"};
    std::string intitule{"Langues"};
    double coefficient{1.5};
    ueAChoix ue_choix{code, intitule, ectsCommun, coefficient};

    REQUIRE_EQ(ue_choix.code(), code);
    REQUIRE_EQ(ue_choix.intitule(), intitule);
    REQUIRE_EQ(ue_choix.ects(), ectsCommun);
    REQUIRE_EQ(ue_choix.coefficient(), doctest::Approx(coefficient));
}


TEST_CASE("Le renvoi d'une UE contenu dans une UE à choix fonctionne correctement")
{
    std::string code{"OPT"};
    std::string intituleChoix{"Option"};
    ueAChoix ue_choix{code, intituleChoix, ectsCommun, coefficientCommun};
    std::string codePremier{"S1"};
    std::string codeSecond{"S2"};
    volumeHoraire heuresPremier{0, 10, 20, 0};
    volumeHoraire heuresSecond{0, 5, 5, 0};
    ue_choix.ajouterChoix(creerUeSimple(codePremier, heuresPremier));
    ue_choix.ajouterChoix(creerUeSimple(codeSecond, heuresSecond));

    // une UE est toujours ajouté à la fin de la liste de choix
    REQUIRE_EQ(ue_choix.choix(0).code(), codePremier);
    REQUIRE_EQ(ue_choix.choix(1).code(), codeSecond);
}


TEST_CASE("L'ajout d'une UE dans une UE à choix fonctionne")
{
    std::string code{"OPT"};
    std::string intituleChoix{"Option"};
    ueAChoix ue_choix{code, intituleChoix, ectsCommun, coefficientCommun};

    std::string codeUeSimple{"S1"};
    std::string codeUeComposee{"C1"};
    volumeHoraire heuresSimple;
    volumeHoraire heuresMatiereA;
    volumeHoraire heuresMatiereB;

    SUBCASE("La liste de choix est vide")
    {
        SUBCASE("On ajoute une UE simple")
        {
            heuresSimple = {0, 10, 20, 0};
            ue_choix.ajouterChoix(creerUeSimple(codeUeSimple, heuresSimple));

            REQUIRE_EQ(ue_choix.choix(0).code(), codeUeSimple);
            verifierHeures(ue_choix.heures(), heuresSimple);
        }

        SUBCASE("On ajoute une UE composee")
        {
            heuresMatiereA = {0, 5, 10, 0};
            heuresMatiereB = {2, 5, 10, 15};
            volumeHoraire heuresAttendues{2, 10, 20, 15};
            ue_choix.ajouterChoix(creerUeComposee(codeUeComposee, heuresMatiereA, heuresMatiereB));
            REQUIRE_EQ(ue_choix.choix(0).code(), codeUeComposee);
            verifierHeures(ue_choix.heures(), heuresAttendues);
        }
    }

    SUBCASE("La liste de choix n'est pas vide")
    {
        std::string codeInitial{"S0"};
        volumeHoraire heuresInitiales{0, 10, 20, 0};
        ue_choix.ajouterChoix(creerUeSimple(codeInitial, heuresInitiales));

        SUBCASE("On ajoute une UE simple")
        {
            heuresSimple = {0, 5, 10, 0};
            ue_choix.ajouterChoix(creerUeSimple(codeUeSimple, heuresSimple));

            REQUIRE_EQ(ue_choix.choix(1).code(), codeUeSimple);
        }

        SUBCASE("On ajoute une UE composée")
        {
            heuresMatiereA = {0, 3, 6, 0};
            heuresMatiereB = {0, 3, 6, 0};
            ue_choix.ajouterChoix(creerUeComposee(codeUeComposee, heuresMatiereA, heuresMatiereB));

            REQUIRE_EQ(ue_choix.choix(1).code(), codeUeComposee);
        }
    }
}

TEST_CASE("Le nombre de choix dans l'UE à choix est correct")
{
    std::string code{"OPT"};
    std::string intituleChoix{"Option"};
    ueAChoix ue_choix{code, intituleChoix, ectsCommun, coefficientCommun};

    std::string codeUeSimple{"S1"};
    std::string codeUeComposee{"C1"};
    volumeHoraire heuresSimple{0, 10, 20, 0};
    volumeHoraire heuresMatiereA{0, 5, 10, 0};
    volumeHoraire heuresMatiereB{2, 5, 10, 15};
    int nombreAttendu;

    SUBCASE("La liste de choix est vide")
    {
        SUBCASE("Le nombre de choix dans une liste vide")
        {
            nombreAttendu = 0;
            REQUIRE_EQ(ue_choix.nombreDeChoix(), nombreAttendu);
        }
        nombreAttendu = 1;
        SUBCASE("Le nombre de choix après ajout d'une UE simple dans une liste vide")
        {

            ue_choix.ajouterChoix(creerUeSimple(codeUeSimple, heuresSimple));
            REQUIRE_EQ(ue_choix.nombreDeChoix(), nombreAttendu);
        }

        SUBCASE("Le nombre de choix après ajout d'une UE composée dans une liste vide")
        {
            ue_choix.ajouterChoix(creerUeComposee(codeUeComposee, heuresMatiereA, heuresMatiereB));
            REQUIRE_EQ(ue_choix.nombreDeChoix(), nombreAttendu);
        }
    }

    SUBCASE("Le nombre de choix après ajout d'une UE dans une liste de plusieurs UEs")
    {
        std::string codeAjoute{"S2"};
        volumeHoraire heuresAjoutees{1, 1, 1, 1};
        nombreAttendu = 3;
        ue_choix.ajouterChoix(creerUeSimple(codeUeSimple, heuresSimple));
        ue_choix.ajouterChoix(creerUeComposee(codeUeComposee, heuresMatiereA, heuresMatiereB));
        ue_choix.ajouterChoix(creerUeSimple(codeAjoute, heuresAjoutees));
        REQUIRE_EQ(ue_choix.nombreDeChoix(), nombreAttendu);
    }
}


TEST_CASE("Les heures de cours d'une UE à choix")
{
    std::string code{"OPT"};
    std::string intituleChoix{"Option"};
    ueAChoix ue_choix{code, intituleChoix, ectsCommun, coefficientCommun};

    std::string codeUeSimple{"S1"};
    std::string codeAjoute;
    volumeHoraire heuresAjoutees;
    volumeHoraire heuresAttendues;

    SUBCASE("les heures d'une UE à choix vide")
    {
        heuresAttendues = {0, 0, 0, 0};
        verifierHeures(ue_choix.heures(), heuresAttendues);
    }

    SUBCASE("Les heures après l'ajout d'une UE")
    {
        volumeHoraire heuresSimple{2, 10, 20, 30};
        ue_choix.ajouterChoix(creerUeSimple(codeUeSimple, heuresSimple));
        verifierHeures(ue_choix.heures(), heuresSimple);
    }

    SUBCASE("après l'ajout d'une UE dans une liste non vide")
    {
        volumeHoraire heuresInitiales{0, 10, 20, 0};
        ue_choix.ajouterChoix(creerUeSimple(codeUeSimple, heuresInitiales));
        verifierHeures(ue_choix.heures(), heuresInitiales);

        SUBCASE("Ajout d'une UE aux heures inférieures")
        {
            codeAjoute = "S2";
            heuresAjoutees = {0, 5, 10, 0};
            ue_choix.ajouterChoix(creerUeSimple(codeAjoute, heuresAjoutees));
            verifierHeures(ue_choix.heures(), heuresInitiales);
        }

        SUBCASE("Ajout d'une UE aux heures supérieures")
        {
            codeAjoute = "S3";
            heuresAjoutees = {1, 15, 30, 5};
            ue_choix.ajouterChoix(creerUeSimple(codeAjoute, heuresAjoutees));
            verifierHeures(ue_choix.heures(), heuresAjoutees);
        }

        SUBCASE("Ajout d'une UE aux heures mixtes")
        {
            codeAjoute = "S4";
            heuresAjoutees = {4, 2, 25, 0};
            // Les heures attendues sont les maximums de chaque catégories de cours
            heuresAttendues = {4, 10, 25, 0};
            ue_choix.ajouterChoix(creerUeSimple(codeAjoute, heuresAjoutees));
            verifierHeures(ue_choix.heures(), heuresAttendues);
        }
    }
}
