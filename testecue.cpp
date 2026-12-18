#include "doctest.h"
#include "ecue.h"
#include "ueComposee.h"
#include "volumeHoraire.h"
using namespace std;
TEST_CASE("Les informations d'une ecue sont correctes")
{
  const string intitule {"Algorithmique"};
  const double coefficient {1.5};
  const volumeHoraire volume {1, 2, 3, 4};
  ecue matiere {intitule, coefficient, volume};
  SUBCASE("L'intitulé est correct")
  {
    string intituleObtenu {matiere.intitule()};
    REQUIRE_EQ(intituleObtenu, intitule);
  }
  SUBCASE("Le coefficient est correct")
  {
    double coefficientObtenu {matiere.coefficient()};
    REQUIRE_EQ(coefficientObtenu, coefficient);
  }
  SUBCASE("Le volume horaire est correct")
  {
    volumeHoraire volumeObtenu {matiere.heures()};
    SUBCASE("Les heures de CI sont correctes")
    {
      REQUIRE_EQ(volumeObtenu.heuresCI(), 1);
    }
    SUBCASE("Les heures de CM sont correctes")
    {
      REQUIRE_EQ(volumeObtenu.heuresCM(), 2);
    }
    SUBCASE("Les heures de TD sont correctes")
    {
      REQUIRE_EQ(volumeObtenu.heuresTD(), 3);
    }
    SUBCASE("Les heures de TP sont correctes")
    {
      REQUIRE_EQ(volumeObtenu.heuresTP(), 4);
    }
  }
}

TEST_CASE("Les valeurs limites d'une ecue sont correctes")
{
  ecue matiere {"", 0.0, volumeHoraire{}};
  SUBCASE("L'intitulé vide est correct")
  {
    std::string intituleObtenu {matiere.intitule()};
    REQUIRE_EQ(intituleObtenu, "");
  }
  SUBCASE("Le coefficient nul est correct")
  {
    REQUIRE_EQ(matiere.coefficient(), 0.0);
  }
  SUBCASE("Le volume horaire nul est correct")
  {
    volumeHoraire volumeObtenu {matiere.heures()};
    REQUIRE_EQ(volumeObtenu.heuresCI(), 0);
    REQUIRE_EQ(volumeObtenu.heuresCM(), 0);
    REQUIRE_EQ(volumeObtenu.heuresTD(), 0);
    REQUIRE_EQ(volumeObtenu.heuresTP(), 0);
  }
}
