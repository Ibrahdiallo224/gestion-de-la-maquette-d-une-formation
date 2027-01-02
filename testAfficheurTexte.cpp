#include "doctest.h"
#include "afficheurTexte.h"
#include "semestre.h"
#include "maquette.h"
#include "ueSimple.h"
#include "ueComposee.h"
#include "ueAChoix.h"
#include "ecue.h"
#include "volumeHoraire.h"

#include <memory>
#include <sstream>
#include <string>

TEST_CASE("La classe afficheurTexte est correcte")
{
    std::string formation {"L3 MIAGE"};
    maquette m {formation};
    std::ostringstream sortie;
    afficheurTexte a {sortie};

    std::string enTeteAttendu {"Maquette : " + formation + "\n"};
    std::string semestre1VideAttendu {"\nSemestre 1\nTotal semestre 1 : 0 ECTS, CI 0, CM 0, TD 0, TP 0\n"};
    std::string semestre2VideAttendu {"\nSemestre 2\nTotal semestre 2 : 0 ECTS, CI 0, CM 0, TD 0, TP 0\n"};

    SUBCASE("Une maquette sans UE affiche la formation et deux semestres vides")
    {
        std::string texteAttendu {enTeteAttendu + semestre1VideAttendu + semestre2VideAttendu};

        a.afficher(m);

        REQUIRE_EQ(texteAttendu, sortie.str());
    }
    SUBCASE("Chaque type d'UE est affiche correctement")
    {
        SUBCASE("Une ueSimple est affichee sur une ligne avec ses informations et ses heures")
        {
            m.ajouterUE(1, std::make_unique<ueSimple>("UE61", "Graphes", 5, 4.0, volumeHoraire {0, 12, 20, 8}));
            std::string texteAttendu {enTeteAttendu
                + "\nSemestre 1\n"
                + "UE61 Graphes : 5 ECTS, coefficient 4, CI 0, CM 12, TD 20, TP 8\n"
                + "Total semestre 1 : 5 ECTS, CI 0, CM 12, TD 20, TP 8\n"
                + semestre2VideAttendu};

            a.afficher(m);

            REQUIRE_EQ(texteAttendu, sortie.str());
        }
        SUBCASE("Une ueComposee est suivie de ses ECUE decalees")
        {
            auto u {std::make_unique<ueComposee>("UE62", "Communication", 3, 2.5)};
            u->ajouterMatiere(ecue {"Anglais", 1.0, volumeHoraire {0, 0, 18, 0}});
            u->ajouterMatiere(ecue {"Allemand", 1.5, volumeHoraire {0, 0, 12, 0}});
            m.ajouterUE(1, std::move(u));
            std::string texteAttendu {enTeteAttendu
                + "\nSemestre 1\n"
                + "UE62 Communication (UE composee) : 3 ECTS, coefficient 2.5, CI 0, CM 0, TD 30, TP 0\n"
                + "    Anglais : coefficient 1, CI 0, CM 0, TD 18, TP 0\n"
                + "    Allemand : coefficient 1.5, CI 0, CM 0, TD 12, TP 0\n"
                + "Total semestre 1 : 3 ECTS, CI 0, CM 0, TD 30, TP 0\n"
                + semestre2VideAttendu};

            a.afficher(m);

            REQUIRE_EQ(texteAttendu, sortie.str());
        }
        SUBCASE("Une ueAChoix affiche ses UE decalees et separees par OU")
        {
            auto u {std::make_unique<ueAChoix>("UE63", "Option", 4, 2.0)};
            u->ajouterChoix(std::make_unique<ueSimple>("UE631", "Web", 4, 2.0, volumeHoraire {0, 10, 10, 10}));
            u->ajouterChoix(std::make_unique<ueSimple>("UE632", "IA", 4, 2.0, volumeHoraire {0, 15, 5, 5}));
            m.ajouterUE(1, std::move(u));
            std::string texteAttendu {enTeteAttendu
                + "\nSemestre 1\n"
                + "UE63 Option (UE a choix) : 4 ECTS, coefficient 2, CI 0, CM 15, TD 10, TP 10\n"
                + "    au choix :\n"
                + "    UE631 Web : 4 ECTS, coefficient 2, CI 0, CM 10, TD 10, TP 10\n"
                + "    OU\n"
                + "    UE632 IA : 4 ECTS, coefficient 2, CI 0, CM 15, TD 5, TP 5\n"
                + "Total semestre 1 : 4 ECTS, CI 0, CM 15, TD 10, TP 10\n"
                + semestre2VideAttendu};

            a.afficher(m);

            REQUIRE_EQ(texteAttendu, sortie.str());
        }
        SUBCASE("Les UE d'une ueAChoix contenue dans une ueAChoix sont decalees deux fois")
        {
            auto langue {std::make_unique<ueAChoix>("UE64", "Langue", 2, 1.0)};
            auto autres {std::make_unique<ueAChoix>("UE642", "Autres langues", 2, 1.0)};
            autres->ajouterChoix(std::make_unique<ueSimple>("UE6421", "Italien", 2, 1.0, volumeHoraire {0, 0, 20, 0}));
            autres->ajouterChoix(std::make_unique<ueSimple>("UE6422", "Chinois", 2, 1.0, volumeHoraire {0, 4, 16, 0}));
            langue->ajouterChoix(std::move(autres));
            m.ajouterUE(1, std::move(langue));
            std::string texteAttendu {enTeteAttendu
                + "\nSemestre 1\n"
                + "UE64 Langue (UE a choix) : 2 ECTS, coefficient 1, CI 0, CM 4, TD 20, TP 0\n"
                + "    au choix :\n"
                + "    UE642 Autres langues (UE a choix) : 2 ECTS, coefficient 1, CI 0, CM 4, TD 20, TP 0\n"
                + "        au choix :\n"
                + "        UE6421 Italien : 2 ECTS, coefficient 1, CI 0, CM 0, TD 20, TP 0\n"
                + "        OU\n"
                + "        UE6422 Chinois : 2 ECTS, coefficient 1, CI 0, CM 4, TD 16, TP 0\n"
                + "Total semestre 1 : 2 ECTS, CI 0, CM 4, TD 20, TP 0\n"
                + semestre2VideAttendu};

            a.afficher(m);

            REQUIRE_EQ(texteAttendu, sortie.str());
        }
    }
    SUBCASE("Le total d'un semestre additionne les ECTS et les heures de ses UE")
    {
        m.ajouterUE(2, std::make_unique<ueSimple>("UE71", "Java", 4, 3.0, volumeHoraire {0, 10, 0, 10}));
        m.ajouterUE(2, std::make_unique<ueSimple>("UE72", "Reseaux", 3, 2.0, volumeHoraire {2, 9, 5, 0}));
        std::string texteAttendu {enTeteAttendu
            + semestre1VideAttendu
            + "\nSemestre 2\n"
            + "UE71 Java : 4 ECTS, coefficient 3, CI 0, CM 10, TD 0, TP 10\n"
            + "UE72 Reseaux : 3 ECTS, coefficient 2, CI 2, CM 9, TD 5, TP 0\n"
            + "Total semestre 2 : 7 ECTS, CI 2, CM 19, TD 5, TP 10\n"};

        a.afficher(m);

        REQUIRE_EQ(texteAttendu, sortie.str());
    }
    SUBCASE("Une UE retiree n'est plus affichee")
    {
        std::string codeRetire {"UE61"};
        m.ajouterUE(1, std::make_unique<ueSimple>(codeRetire, "Graphes", 5, 4.0, volumeHoraire {0, 12, 20, 8}));
        m.retirerUE(1, codeRetire);
        std::string texteAttendu {enTeteAttendu + semestre1VideAttendu + semestre2VideAttendu};

        a.afficher(m);

        REQUIRE_EQ(texteAttendu, sortie.str());
    }
}
