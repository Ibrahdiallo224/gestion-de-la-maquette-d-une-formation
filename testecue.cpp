#include "doctest.h"
#include "ecue.h"
#include "ueComposee.h"
#include "volumeHoraire.h"
using namespace std;

TEST_CASE("les informations d'une ecue sont correctes")
{
    string intitule{"Algorithmique"};
    double coefficient{1.5};
    int heuresCI{1}, heuresCM{2}, heuresTD{3}, heuresTP{4};
    volumeHoraire volume{heuresCI, heuresCM, heuresTD, heuresTP};
    ecue matiere{intitule, coefficient, volume};

    SUBCASE("l'intitule est correct")
    {
        REQUIRE_EQ(matiere.intitule(), intitule);
    }
    SUBCASE("le coefficient est correct")
    {
        REQUIRE_EQ(matiere.coefficient(), coefficient);
    }
    SUBCASE("le volume horaire est correct")
    {
        volumeHoraire volumeObtenu{matiere.heures()};
        REQUIRE_EQ(volumeObtenu.heuresCI(), heuresCI);
        REQUIRE_EQ(volumeObtenu.heuresCM(), heuresCM);
        REQUIRE_EQ(volumeObtenu.heuresTD(), heuresTD);
        REQUIRE_EQ(volumeObtenu.heuresTP(), heuresTP);
    }
}

TEST_CASE("les valeurs limites d'une ecue sont correctes")
{
    string intituleVide{""};
    double coefficientNul{0.0};
    int heuresAttendu{0};
    volumeHoraire volumeVide{};
    ecue matiere{intituleVide, coefficientNul, volumeVide};

    SUBCASE("l'intitule vide est correct")
    {
        REQUIRE_EQ(matiere.intitule(), intituleVide);
    }
    SUBCASE("le coefficient nul est correct")
    {
        REQUIRE_EQ(matiere.coefficient(), coefficientNul);
    }
    SUBCASE("le volume horaire nul est correct")
    {
        volumeHoraire volumeObtenu{matiere.heures()};
        REQUIRE_EQ(volumeObtenu.heuresCI(), heuresAttendu);
        REQUIRE_EQ(volumeObtenu.heuresCM(), heuresAttendu);
        REQUIRE_EQ(volumeObtenu.heuresTD(), heuresAttendu);
        REQUIRE_EQ(volumeObtenu.heuresTP(), heuresAttendu);
    }
}
