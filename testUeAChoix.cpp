#include <memory>
#include "doctest.h"
#include "ueAChoix.h"
#include "ueSimple.h"
#include "ueComposee.h"
#include "ecue.h"


void verifierHeures(const volumeHoraire& v, int ci, int cm, int td, int tp)
{
        REQUIRE_EQ(v.heuresCI(), ci);
        REQUIRE_EQ(v.heuresCM(), cm);
        REQUIRE_EQ(v.heuresTD(), td);
        REQUIRE_EQ(v.heuresTP(), tp);
}


std::unique_ptr<ue> creerUeSimple(const std::string& code, const volumeHoraire& v)
{
    return std::make_unique<ueSimple>(code, "Simple " + code, 3, 1.0, v);
}


std::unique_ptr<ue> creerUeComposee(const std::string& code, const volumeHoraire& a, const volumeHoraire& b)
{
    auto u = std::make_unique<ueComposee>(code, "Composee " + code, 3, 1.0);
    u->ajouterMatiere(ecue{"Matiere A", 1.0, a});
    u->ajouterMatiere(ecue{"Matiere B", 1.0, b});
    return u;
}


TEST_CASE("On construit une ue a choix") {
    ueAChoix u{"LANG", "Langues", 3, 1.5};

    REQUIRE_EQ(u.code(), "LANG");
    REQUIRE_EQ(u.intitule(), "Langues");
    REQUIRE_EQ(u.ects(), 3);
    REQUIRE_EQ(u.coefficient(), doctest::Approx(1.5));
}

TEST_CASE("On ajoute une UE au choix") {
    ueAChoix u{"OPT", "Option", 3, 1.0};

    SUBCASE("La liste de choix est vide") {
        SUBCASE("On ajoute une UE simple") {
            u.ajouterChoix(creerUeSimple("S1", volumeHoraire{0, 10, 20, 0}));
            REQUIRE_EQ(u.choix(0).code(), "S1");
            verifierHeures(u.heures(), 0, 10, 20, 0);
        }

        SUBCASE("On ajoute une UE composee") {
            u.ajouterChoix(creerUeComposee("C1", volumeHoraire{0, 5, 10, 0}, volumeHoraire{2, 5, 10, 15}));
            REQUIRE_EQ(u.choix(0).code(), "C1");
            verifierHeures(u.heures(), 2, 10, 20, 15);
        }
    }

    SUBCASE("La liste de choix n'est pas vide") {
        u.ajouterChoix(creerUeSimple("S0", volumeHoraire{0, 10, 20, 0}));

        SUBCASE("On ajoute une UE simple") {
                u.ajouterChoix(creerUeSimple("S1", volumeHoraire{0, 5, 10, 0}));
                REQUIRE_EQ(u.choix(1).code(), "S1");

        }
        SUBCASE("On ajoute une UE composée") {
            u.ajouterChoix(creerUeComposee("C1", volumeHoraire{0, 3, 6, 0}, volumeHoraire{0, 3, 6, 0}));
            REQUIRE_EQ(u.choix(1).code(), "C1");
        }
    }
}

TEST_CASE("Le nombre de choix dans l'UE à choix") {
    ueAChoix u{"OPT", "Option", 3, 1.0};

    SUBCASE("La liste de choix est vide") {
        SUBCASE("Le nombre de choix dans une liste vide") {
            REQUIRE_EQ(u.nombreDeChoix(), 0);
        }

        SUBCASE("Le nombre de choix après ajout d'une UE simple dans une liste vide") {
            u.ajouterChoix(creerUeSimple("S1", volumeHoraire{0, 10, 20, 0}));
            REQUIRE_EQ(u.nombreDeChoix(), 1);
        }
        SUBCASE("Le nombre de choix après ajout d'une UE composée dans une liste vide") {
            u.ajouterChoix(creerUeComposee("C1", volumeHoraire{0, 5, 10, 0}, volumeHoraire{2, 5, 10, 15}));
            REQUIRE_EQ(u.nombreDeChoix(), 1);
        }
    }

    SUBCASE("Le nombre de choix après ajout d'une UE dans une liste de plusieurs UEs") {
        u.ajouterChoix(creerUeSimple("S1", volumeHoraire{0, 10, 20, 0}));
        u.ajouterChoix(creerUeComposee("C1", volumeHoraire{0, 5, 10, 0}, volumeHoraire{2, 5, 10, 15}));
        u.ajouterChoix(creerUeSimple("S2", volumeHoraire{1, 1, 1, 1}));
        REQUIRE_EQ(u.nombreDeChoix(), 3);
    }
}



TEST_CASE("Le renvoi d'une UE contenu dans une UE à choix") {
    ueAChoix u{"OPT", "Option", 3, 1.0};
    u.ajouterChoix(creerUeSimple("S1", volumeHoraire{0, 10, 20, 0}));
    u.ajouterChoix(creerUeSimple("S2", volumeHoraire{0, 5, 5, 0}));
    REQUIRE_EQ(u.choix(0).code(), "S1");
    REQUIRE_EQ(u.choix(1).code(), "S2");
}



TEST_CASE("Les heures de cours d'une UE à choix") {
    ueAChoix u{"OPT", "Option", 3, 1.0};

    SUBCASE("les heures d'une UE à choix vide") {
        verifierHeures(u.heures(), 0, 0, 0, 0);
    }

    SUBCASE("Les heures après l'ajout d'une UE") {
        u.ajouterChoix(creerUeSimple("S1", volumeHoraire{2, 10, 20, 30}));
        verifierHeures(u.heures(), 2, 10, 20, 30);
    }

    SUBCASE("après l'ajout d'une UE dans une liste non vide") {
        u.ajouterChoix(creerUeSimple("S1", volumeHoraire{0, 10, 20, 0}));
        verifierHeures(u.heures(), 0, 10, 20, 0);

        SUBCASE("Ajout d'une UE aux heures inférieures") {
            u.ajouterChoix(creerUeSimple("S2", volumeHoraire{0, 5, 10, 0}));
            verifierHeures(u.heures(), 0, 10, 20, 0);
        }

        SUBCASE("Ajout d'une UE aux heures supérieures") {
            u.ajouterChoix(creerUeSimple("S3", volumeHoraire{1, 15, 30, 5}));
            verifierHeures(u.heures(), 1, 15, 30, 5);
        }

        SUBCASE("Ajout d'une UE aux heures mixtes") {
            u.ajouterChoix(creerUeSimple("S4", volumeHoraire{4, 2, 25, 0}));
            verifierHeures(u.heures(), 4, 10, 25, 0);
        }
    }
}
