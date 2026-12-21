#include "doctest.h"
#include "ecue.h"
#include "ueComposee.h"
#include "volumeHoraire.h"
using namespace std;

TEST_CASE("les informations d'une ueComposee sont correctes")
{
    string code{"UE101"};
    string intitule{"Informatique"};
    int ects{6};
    double coefficient{2.5};
    ueComposee ueCompose{code, intitule, ects, coefficient};

    SUBCASE("le code est correct")
    {
        REQUIRE_EQ(ueCompose.code(), code);
    }
    SUBCASE("l'intitule est correct")
    {
        REQUIRE_EQ(ueCompose.intitule(), intitule);
    }
    SUBCASE("les ECTS sont corrects")
    {
        REQUIRE_EQ(ueCompose.ects(), ects);
    }
    SUBCASE("le coefficient est correct")
    {
        REQUIRE_EQ(ueCompose.coefficient(), coefficient);
    }
}

TEST_CASE("les heures d'une ueComposee sont correctes")
{
    ueComposee ueCompose{"UE101", "Informatique", 6, 2.5};

    int ciAlgo{1}, cmAlgo{10}, tdAlgo{12}, tpAlgo{6};
    int ciReseaux{2}, cmReseaux{20}, tdReseaux{8}, tpReseaux{4};
    int ciSystemes{3}, cmSystemes{5}, tdSystemes{0}, tpSystemes{9};
    volumeHoraire v1{ciAlgo, cmAlgo, tdAlgo, tpAlgo};
    volumeHoraire v2 {ciReseaux, cmReseaux, tdReseaux, tpReseaux};
    volumeHoraire v3{ciSystemes, cmSystemes, tdSystemes, tpSystemes};
    ecue algo{"Algorithmique", 1.0,v1 };
    ecue reseaux{"Reseaux", 2.0,v2 };
    ecue systemes{"Systemes", 1.0, v3};

    SUBCASE("sans matiere, toutes les heures sont nulles")
    {
        volumeHoraire heures{ueCompose.heures()};
        int heuresAttendu{0};
        REQUIRE_EQ(heures.heuresCI(), heuresAttendu);
        REQUIRE_EQ(heures.heuresCM(), heuresAttendu);
        REQUIRE_EQ(heures.heuresTD(), heuresAttendu);
        REQUIRE_EQ(heures.heuresTP(), heuresAttendu);
    }
    SUBCASE("avec une matiere, les heures sont celles de la matiere")
    {
        ueCompose.ajouterMatiere(algo);
        volumeHoraire heures{ueCompose.heures()};
        REQUIRE_EQ(heures.heuresCI(), ciAlgo);
        REQUIRE_EQ(heures.heuresCM(), cmAlgo);
        REQUIRE_EQ(heures.heuresTD(), tdAlgo);
        REQUIRE_EQ(heures.heuresTP(), tpAlgo);
    }
    SUBCASE("avec plusieurs matieres, chaque type d'heure est additionne")
    {
        ueCompose.ajouterMatiere(algo);
        ueCompose.ajouterMatiere(reseaux);
        ueCompose.ajouterMatiere(systemes);
        volumeHoraire heures{ueCompose.heures()};
        int ciAttendu{ciAlgo + ciReseaux + ciSystemes};
        int cmAttendu{cmAlgo + cmReseaux + cmSystemes};
        int tdAttendu{tdAlgo + tdReseaux + tdSystemes};
        int tpAttendu{tpAlgo + tpReseaux + tpSystemes};
        REQUIRE_EQ(heures.heuresCI(), ciAttendu);
        REQUIRE_EQ(heures.heuresCM(), cmAttendu);
        REQUIRE_EQ(heures.heuresTD(), tdAttendu);
        REQUIRE_EQ(heures.heuresTP(), tpAttendu);
    }
    SUBCASE("une matiere ajoutee deux fois compte deux fois")
    {
        ueCompose.ajouterMatiere(algo);
        ueCompose.ajouterMatiere(algo);
        volumeHoraire heures{ueCompose.heures()};
        int ciAttendu{ciAlgo + ciAlgo};
        int cmAttendu{cmAlgo + cmAlgo};
        int tdAttendu{tdAlgo + tdAlgo};
        int tpAttendu{tpAlgo + tpAlgo};
        REQUIRE_EQ(heures.heuresCI(), ciAttendu);
        REQUIRE_EQ(heures.heuresCM(), cmAttendu);
        REQUIRE_EQ(heures.heuresTD(), tdAttendu);
        REQUIRE_EQ(heures.heuresTP(), tpAttendu);
    }
    SUBCASE("les heures sont les memes via une reference vers ue")
    {
        ueCompose.ajouterMatiere(algo);
        const ue& base{ueCompose};
        volumeHoraire heures{base.heures()};
        REQUIRE_EQ(heures.heuresCI(), ciAlgo);
        REQUIRE_EQ(heures.heuresCM(), cmAlgo);
        REQUIRE_EQ(heures.heuresTD(), tdAlgo);
        REQUIRE_EQ(heures.heuresTP(), tpAlgo);
    }
}
