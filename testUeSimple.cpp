#include "doctest.h"
#include "ueSimple.h"

#include <memory>
#include <string>

TEST_CASE("La classe ueSimple est correcte")
{
    SUBCASE("Une ueSimple est construite correctement")
    {
        std::string codeAttendu {"UE61"};
        std::string intituleAttendu {"Graphes"};
        int ectsAttendus {5};
        double coefficientAttendu {4.0};

        SUBCASE("Avec des heures donnees")
        {
            int heuresCIAttendues {0}, heuresCMAttendues {12}, heuresTDAttendues {20}, heuresTPAttendues {8};

            ueSimple u {codeAttendu, intituleAttendu, ectsAttendus, coefficientAttendu,
                        volumeHoraire {heuresCIAttendues, heuresCMAttendues, heuresTDAttendues, heuresTPAttendues}};

            REQUIRE_EQ(codeAttendu, u.code());
            REQUIRE_EQ(intituleAttendu, u.intitule());
            REQUIRE_EQ(ectsAttendus, u.ects());
            REQUIRE_EQ(coefficientAttendu, u.coefficient());
            REQUIRE_EQ(heuresCIAttendues, u.heures().heuresCI());
            REQUIRE_EQ(heuresCMAttendues, u.heures().heuresCM());
            REQUIRE_EQ(heuresTDAttendues, u.heures().heuresTD());
            REQUIRE_EQ(heuresTPAttendues, u.heures().heuresTP());
        }
        SUBCASE("Avec un volume horaire vide")
        {
            int heuresAttendues {0};

            ueSimple u {codeAttendu, intituleAttendu, ectsAttendus, coefficientAttendu, volumeHoraire {}};

            REQUIRE_EQ(heuresAttendues, u.heures().heuresCI());
            REQUIRE_EQ(heuresAttendues, u.heures().heuresCM());
            REQUIRE_EQ(heuresAttendues, u.heures().heuresTD());
            REQUIRE_EQ(heuresAttendues, u.heures().heuresTP());
        }
    }
    SUBCASE("Les heures d'une ueSimple manipulee comme une ue sont correctes")
    {
        int heuresCIAttendues {0}, heuresCMAttendues {12}, heuresTDAttendues {20}, heuresTPAttendues {8};
        volumeHoraire heuresAttendues {heuresCIAttendues, heuresCMAttendues, heuresTDAttendues, heuresTPAttendues};

        SUBCASE("Avec une reference sur ue")
        {
            ueSimple u {"UE61", "Graphes", 5, 4.0, heuresAttendues};
            const ue& reference {u};

            REQUIRE_EQ(heuresCIAttendues, reference.heures().heuresCI());
            REQUIRE_EQ(heuresCMAttendues, reference.heures().heuresCM());
            REQUIRE_EQ(heuresTDAttendues, reference.heures().heuresTD());
            REQUIRE_EQ(heuresTPAttendues, reference.heures().heuresTP());
        }
        SUBCASE("Avec un unique_ptr sur ue")
        {
            std::unique_ptr<ue> pointeur {std::make_unique<ueSimple>("UE61", "Graphes", 5, 4.0, heuresAttendues)};

            REQUIRE_EQ(heuresCIAttendues, pointeur->heures().heuresCI());
            REQUIRE_EQ(heuresCMAttendues, pointeur->heures().heuresCM());
            REQUIRE_EQ(heuresTDAttendues, pointeur->heures().heuresTD());
            REQUIRE_EQ(heuresTPAttendues, pointeur->heures().heuresTP());
        }
    }
}
