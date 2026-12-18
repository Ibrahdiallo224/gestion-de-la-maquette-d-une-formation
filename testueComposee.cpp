#include "doctest.h"
#include "ecue.h"
#include "ueComposee.h"
#include "volumeHoraire.h"
using namespace std;

TEST_CASE("Les informations d'une ueComposee sont correctes")
{
  ueComposee ueCompose {"UE101", "Informatique", 6, 2.5};
  SUBCASE("Le code est correct")
  {
    string codeObtenu {ueCompose.code()};
    REQUIRE_EQ(codeObtenu, "UE101");
  }
  SUBCASE("L'intitulé est correct")
  {
    string intituleObtenu {ueCompose.intitule()};
    REQUIRE_EQ(intituleObtenu, "Informatique");
  }
  SUBCASE("Les ECTS sont corrects")
  {
    REQUIRE_EQ(ueCompose.ects(), 6);
  }
  SUBCASE("Le coefficient est correct")
  {
    REQUIRE_EQ(ueCompose.coefficient(), 2.5);
  }
}

TEST_CASE("Les heures d'une ueComposee sont correctes")
{
  SUBCASE("Les heures d'une ueComposee sans matière sont correctes")
  {
    ueComposee uecompose {"UE101", "Informatique", 6, 2.5};
    volumeHoraire heures {uecompose.heures()};
    const int heuresAttendues {0};
    REQUIRE_EQ(heures.heuresCI(), heuresAttendues);
    REQUIRE_EQ(heures.heuresCM(), heuresAttendues);
    REQUIRE_EQ(heures.heuresTD(), heuresAttendues);
    REQUIRE_EQ(heures.heuresTP(), heuresAttendues);
  }
  SUBCASE("Les heures d'une ueComposee avec une matière sont correctes")
  {
    ueComposee uecompose {"UE101", "Informatique", 6, 2.5};
    uecompose.ajouterMatiere(ecue{"Algorithmique", 1.0, volumeHoraire{1, 2, 3, 4}});
    volumeHoraire heures {uecompose.heures()};
    REQUIRE_EQ(heures.heuresCI(), 1);
    REQUIRE_EQ(heures.heuresCM(), 2);
    REQUIRE_EQ(heures.heuresTD(), 3);
    REQUIRE_EQ(heures.heuresTP(), 4);
  }
  SUBCASE("Les heures d'une ueComposee avec plusieurs matières sont correctes")
  {
    ueComposee uecompose {"UE101", "Informatique", 6, 2.5};
    uecompose.ajouterMatiere(ecue{"Algorithmique", 1.0, volumeHoraire{1, 10, 12, 6}});
    uecompose.ajouterMatiere(ecue{"Réseaux", 2.0, volumeHoraire{2, 20, 8, 4}});
    uecompose.ajouterMatiere(ecue{"Systèmes", 1.0, volumeHoraire{3, 5, 0, 9}});
    volumeHoraire heures {uecompose.heures()};
    SUBCASE("Les heures de CI sont correctes")
    {
      REQUIRE_EQ(heures.heuresCI(), 1 + 2 + 3);
    }
    SUBCASE("Les heures de CM sont correctes")
    {
      REQUIRE_EQ(heures.heuresCM(), 10 + 20 + 5);
    }
    SUBCASE("Les heures de TD sont correctes")
    {
      REQUIRE_EQ(heures.heuresTD(), 12 + 8 + 0);
    }
    SUBCASE("Les heures de TP sont correctes")
    {
      REQUIRE_EQ(heures.heuresTP(), 6 + 4 + 9);
    }
  }
  SUBCASE("Une matière ajoutée deux fois compte deux fois")
  {
    ueComposee uecompose {"UE101", "Informatique", 6, 2.5};
    ecue matiere {"Algorithmique", 1.0, volumeHoraire{1, 2, 3, 4}};
    uecompose.ajouterMatiere(matiere);
    uecompose.ajouterMatiere(matiere);
    volumeHoraire heures {uecompose.heures()};
    REQUIRE_EQ(heures.heuresCI(), 2);
    REQUIRE_EQ(heures.heuresCM(), 4);
    REQUIRE_EQ(heures.heuresTD(), 6);
    REQUIRE_EQ(heures.heuresTP(), 8);
  }
  SUBCASE("Les heures sont correctes via une référence vers ue")
  {
    ueComposee uecompose {"UE101", "Informatique", 6, 2.5};
    uecompose.ajouterMatiere(ecue{"Algorithmique", 1.0, volumeHoraire{1, 2, 3, 4}});
     const ue& base {uecompose};
    volumeHoraire heures {base.heures()};
    REQUIRE_EQ(heures.heuresCI(), 1);
    REQUIRE_EQ(heures.heuresCM(), 2);
    REQUIRE_EQ(heures.heuresTD(), 3);
    REQUIRE_EQ(heures.heuresTP(), 4);
  }
}
