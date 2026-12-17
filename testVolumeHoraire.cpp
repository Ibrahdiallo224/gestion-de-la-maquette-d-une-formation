#include "volumeHoraire.h"
#include "doctest.h"

TEST_CASE("le constructeur de volumeHoraire est correct")
{
    SUBCASE("avec le constructeur par defaut")
    {
        volumeHoraire v{};
        int heuresAttendu{0};
        REQUIRE_EQ(v.heuresCI(), heuresAttendu);
        REQUIRE_EQ(v.heuresCM(), heuresAttendu);
        REQUIRE_EQ(v.heuresTD(), heuresAttendu);
        REQUIRE_EQ(v.heuresTP(), heuresAttendu);
    }
    SUBCASE("avec toutes les heures donnees")
    {
        int heuresCI{1}, heuresCM{2}, heuresTD{3}, heuresTP{4};
        volumeHoraire v{heuresCI, heuresCM, heuresTD, heuresTP};
        REQUIRE_EQ(v.heuresCI(), heuresCI);
        REQUIRE_EQ(v.heuresCM(), heuresCM);
        REQUIRE_EQ(v.heuresTD(), heuresTD);
        REQUIRE_EQ(v.heuresTP(), heuresTP);
    }
    SUBCASE("avec seulement les premieres heures donnees")
    {
        int heuresCI{1}, heuresCM{2};
        int heuresAttendu{0};
        volumeHoraire v{heuresCI, heuresCM};
        REQUIRE_EQ(v.heuresCI(), heuresCI);
        REQUIRE_EQ(v.heuresCM(), heuresCM);
        REQUIRE_EQ(v.heuresTD(), heuresAttendu);
        REQUIRE_EQ(v.heuresTP(), heuresAttendu);
    }
}

TEST_CASE("la somme de deux volumes horaires est correcte")
{
    int ciJava{0}, cmJava{10}, tdJava{0}, tpJava{10};
    int ciReseaux{0}, cmReseaux{9}, tdReseaux{5}, tpReseaux{0};
    volumeHoraire java{ciJava, cmJava, tdJava, tpJava};
    volumeHoraire reseaux{ciReseaux, cmReseaux, tdReseaux, tpReseaux};

    SUBCASE("chaque type d'heure est additionne")
    {
        volumeHoraire somme = java + reseaux;
        REQUIRE_EQ(somme.heuresCI(), ciJava + ciReseaux);
        REQUIRE_EQ(somme.heuresCM(), cmJava + cmReseaux);
        REQUIRE_EQ(somme.heuresTD(), tdJava + tdReseaux);
        REQUIRE_EQ(somme.heuresTP(), tpJava + tpReseaux);
    }
    SUBCASE("la somme ne depend pas de l'ordre")
    {
        volumeHoraire somme1 = java + reseaux;
        volumeHoraire somme2 = reseaux + java;
        REQUIRE_EQ(somme1.heuresCI(), somme2.heuresCI());
        REQUIRE_EQ(somme1.heuresCM(), somme2.heuresCM());
        REQUIRE_EQ(somme1.heuresTD(), somme2.heuresTD());
        REQUIRE_EQ(somme1.heuresTP(), somme2.heuresTP());
    }
    SUBCASE("ajouter un volume vide ne change rien")
    {
        volumeHoraire somme = java + volumeHoraire{};
        REQUIRE_EQ(somme.heuresCI(), ciJava);
        REQUIRE_EQ(somme.heuresCM(), cmJava);
        REQUIRE_EQ(somme.heuresTD(), tdJava);
        REQUIRE_EQ(somme.heuresTP(), tpJava);
    }
    SUBCASE("la somme de deux volumes vides est vide")
    {
        volumeHoraire somme = volumeHoraire{} + volumeHoraire{};
        int heuresAttendu{0};
        REQUIRE_EQ(somme.heuresCI(), heuresAttendu);
        REQUIRE_EQ(somme.heuresCM(), heuresAttendu);
        REQUIRE_EQ(somme.heuresTD(), heuresAttendu);
        REQUIRE_EQ(somme.heuresTP(), heuresAttendu);
    }

}

TEST_CASE("le maximum par type de deux volumes horaires est correct")
{
    int ciJava{0}, cmJava{10}, tdJava{0}, tpJava{10};
    int ciReseaux{0}, cmReseaux{9}, tdReseaux{5}, tpReseaux{0};
    volumeHoraire java{ciJava, cmJava, tdJava, tpJava};
    volumeHoraire reseaux{ciReseaux, cmReseaux, tdReseaux, tpReseaux};

    SUBCASE("chaque maximum vient du bon volume")
    {
        volumeHoraire maximum = java.maximumParType(reseaux);
        REQUIRE_EQ(maximum.heuresCI(), ciJava);
        REQUIRE_EQ(maximum.heuresCM(), cmJava);
        REQUIRE_EQ(maximum.heuresTD(), tdReseaux);
        REQUIRE_EQ(maximum.heuresTP(), tpJava);
    }
    SUBCASE("le maximum ne depend pas de l'ordre")
    {
        volumeHoraire maximum1 = java.maximumParType(reseaux);
        volumeHoraire maximum2 = reseaux.maximumParType(java);
        REQUIRE_EQ(maximum1.heuresCI(), maximum2.heuresCI());
        REQUIRE_EQ(maximum1.heuresCM(), maximum2.heuresCM());
        REQUIRE_EQ(maximum1.heuresTD(), maximum2.heuresTD());
        REQUIRE_EQ(maximum1.heuresTP(), maximum2.heuresTP());
    }
    SUBCASE("le maximum avec un volume vide donne l'autre volume")
    {
        volumeHoraire maximum = volumeHoraire{}.maximumParType(java);
        REQUIRE_EQ(maximum.heuresCI(), ciJava);
        REQUIRE_EQ(maximum.heuresCM(), cmJava);
        REQUIRE_EQ(maximum.heuresTD(), tdJava);
        REQUIRE_EQ(maximum.heuresTP(), tpJava);
    }
    SUBCASE("le maximum d'un volume avec lui-meme donne ce volume")
    {
        volumeHoraire maximum = java.maximumParType(java);
        REQUIRE_EQ(maximum.heuresCI(), ciJava);
        REQUIRE_EQ(maximum.heuresCM(), cmJava);
        REQUIRE_EQ(maximum.heuresTD(), tdJava);
        REQUIRE_EQ(maximum.heuresTP(), tpJava);
    }

}
