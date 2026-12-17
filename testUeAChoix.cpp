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
    auto ue_compose = std::make_unique<ueComposee>(code, "Composee " + code, 3, 1.0);
    ue_compose->ajouterMatiere(ecue{"Matiere A", 1.0, a});
    ue_compose->ajouterMatiere(ecue{"Matiere B", 1.0, b});
    return ue_compose;
}


TEST_CASE("On construit une ue a choix") {
    ueAChoix ue_choix{"LANG", "Langues", 3, 1.5};

    REQUIRE_EQ(ue_choix.code(), "LANG");
    REQUIRE_EQ(ue_choix.intitule(), "Langues");
    REQUIRE_EQ(ue_choix.ects(), 3);
    REQUIRE_EQ(ue_choix.coefficient(), doctest::Approx(1.5));
}

TEST_CASE("On ajoute une UE au choix") {
    ueAChoix ue_choix{"OPT", "Option", 3, 1.0};

    SUBCASE("La liste de choix est vide") {
        SUBCASE("On ajoute une UE simple") {
            ue_choix.ajouterChoix(creerUeSimple("S1", volumeHoraire{0, 10, 20, 0}));
            REQUIRE_EQ(ue_choix.choix(0).code(), "S1");
            verifierHeures(ue_choix.heures(), 0, 10, 20, 0);
        }

        SUBCASE("On ajoute une UE composee") {
            ue_choix.ajouterChoix(creerUeComposee("C1", volumeHoraire{0, 5, 10, 0}, volumeHoraire{2, 5, 10, 15}));
            REQUIRE_EQ(ue_choix.choix(0).code(), "C1");
            verifierHeures(ue_choix.heures(), 2, 10, 20, 15);
        }
    }

    SUBCASE("La liste de choix n'est pas vide") {
        ue_choix.ajouterChoix(creerUeSimple("S0", volumeHoraire{0, 10, 20, 0}));

        SUBCASE("On ajoute une UE simple") {
                ue_choix.ajouterChoix(creerUeSimple("S1", volumeHoraire{0, 5, 10, 0}));
                REQUIRE_EQ(ue_choix.choix(1).code(), "S1");

        }
        SUBCASE("On ajoute une UE composée") {
            ue_choix.ajouterChoix(creerUeComposee("C1", volumeHoraire{0, 3, 6, 0}, volumeHoraire{0, 3, 6, 0}));
            REQUIRE_EQ(ue_choix.choix(1).code(), "C1");
        }
    }
}

TEST_CASE("Le nombre de choix dans l'UE à choix") {
    ueAChoix ue_choix{"OPT", "Option", 3, 1.0};

    SUBCASE("La liste de choix est vide") {
        SUBCASE("Le nombre de choix dans une liste vide") {
            REQUIRE_EQ(ue_choix.nombreDeChoix(), 0);
        }

        SUBCASE("Le nombre de choix après ajout d'une UE simple dans une liste vide") {
            ue_choix.ajouterChoix(creerUeSimple("S1", volumeHoraire{0, 10, 20, 0}));
            REQUIRE_EQ(ue_choix.nombreDeChoix(), 1);
        }
        SUBCASE("Le nombre de choix après ajout d'une UE composée dans une liste vide") {
            ue_choix.ajouterChoix(creerUeComposee("C1", volumeHoraire{0, 5, 10, 0}, volumeHoraire{2, 5, 10, 15}));
            REQUIRE_EQ(ue_choix.nombreDeChoix(), 1);
        }
    }

    SUBCASE("Le nombre de choix après ajout d'une UE dans une liste de plusieurs UEs") {
        ue_choix.ajouterChoix(creerUeSimple("S1", volumeHoraire{0, 10, 20, 0}));
        ue_choix.ajouterChoix(creerUeComposee("C1", volumeHoraire{0, 5, 10, 0}, volumeHoraire{2, 5, 10, 15}));
        ue_choix.ajouterChoix(creerUeSimple("S2", volumeHoraire{1, 1, 1, 1}));
        REQUIRE_EQ(ue_choix.nombreDeChoix(), 3);
    }
}



TEST_CASE("Le renvoi d'une UE contenu dans une UE à choix") {
    ueAChoix ue_choix{"OPT", "Option", 3, 1.0};
    ue_choix.ajouterChoix(creerUeSimple("S1", volumeHoraire{0, 10, 20, 0}));
    ue_choix.ajouterChoix(creerUeSimple("S2", volumeHoraire{0, 5, 5, 0}));
    REQUIRE_EQ(ue_choix.choix(0).code(), "S1");
    REQUIRE_EQ(ue_choix.choix(1).code(), "S2");
}



TEST_CASE("Les heures de cours d'une UE à choix") {
    ueAChoix ue_choix{"OPT", "Option", 3, 1.0};

    SUBCASE("les heures d'une UE à choix vide") {
        verifierHeures(ue_choix.heures(), 0, 0, 0, 0);
    }

    SUBCASE("Les heures après l'ajout d'une UE") {
        ue_choix.ajouterChoix(creerUeSimple("S1", volumeHoraire{2, 10, 20, 30}));
        verifierHeures(ue_choix.heures(), 2, 10, 20, 30);
    }

    SUBCASE("après l'ajout d'une UE dans une liste non vide") {
        ue_choix.ajouterChoix(creerUeSimple("S1", volumeHoraire{0, 10, 20, 0}));
        verifierHeures(ue_choix.heures(), 0, 10, 20, 0);

        SUBCASE("Ajout d'une UE aux heures inférieures") {
            ue_choix.ajouterChoix(creerUeSimple("S2", volumeHoraire{0, 5, 10, 0}));
            verifierHeures(ue_choix.heures(), 0, 10, 20, 0);
        }

        SUBCASE("Ajout d'une UE aux heures supérieures") {
            ue_choix.ajouterChoix(creerUeSimple("S3", volumeHoraire{1, 15, 30, 5}));
            verifierHeures(ue_choix.heures(), 1, 15, 30, 5);
        }

        SUBCASE("Ajout d'une UE aux heures mixtes") {
            ue_choix.ajouterChoix(creerUeSimple("S4", volumeHoraire{4, 2, 25, 0}));
            verifierHeures(ue_choix.heures(), 4, 10, 25, 0);
        }
    }
}
