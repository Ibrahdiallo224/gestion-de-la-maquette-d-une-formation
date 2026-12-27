#include <iostream>
#include <fstream>
#include <string>
#include "volumeHoraire.h"
#include "semestre.h"
#include "maquette.h"
#include "ue.h"
#include "memory"
#include "ueSimple.h"
#include "ueComposee.h"
#include "ueAChoix.h"
#include "ecue.h"
#include "afficheurTexte.h"


using namespace std;
void afficher(const std::string& nom, const volumeHoraire& heures)
{
    std::cout << nom << " : "
              << "CI=" << heures.heuresCI() << " "
              << "CM=" << heures.heuresCM() << " "
              << "TD=" << heures.heuresTD() << " "
              << "TP=" << heures.heuresTP() << "\n";
}

int main()
{

    volumeHoraire v{};
    volumeHoraire allemand{0, 10, 20, 0};
    volumeHoraire espagnol{0, 15, 5, 0};
    afficher("Allemand", allemand);
    afficher("Espagnol", espagnol);
    afficher("Somme", allemand + espagnol);
    afficher("Maximum", allemand.maximumParType(espagnol));

     // ---------- Essais de afficheurTexte ----------
    afficheurTexte affichageEcran {std::cout};

    // Test 1 : maquette vide -> la formation et deux semestres a 0
    std::cout << "\n===== Test 1 : maquette vide =====\n";
    maquette vide {"Maquette vide"};
    affichageEcran.afficher(vide);

    // Test 2 : maquette complete, un exemple de chaque type d'UE
    std::cout << "\n===== Test 2 : maquette complete =====\n";
    maquette m {"L3 MIAGE"};

    // UE simple
    m.ajouterUE(1, std::make_unique<ueSimple>("UE61", "Graphes", 5, 4.0, volumeHoraire {0, 12, 20, 8}));

    // UE composee : ses heures doivent etre la somme de ses ECUE (TD 18 + 18 = 36)
    auto communication = std::make_unique<ueComposee>("UE62", "Communication", 3, 2.8);
    communication->ajouterMatiere(ecue {"Anglais", 1.0, volumeHoraire {0, 0, 18, 0}});
    communication->ajouterMatiere(ecue {"Allemand", 1.0, volumeHoraire {0, 0, 18, 0}});
    m.ajouterUE(1, std::move(communication));

    // UE a choix : ses heures doivent etre le maximum par type (CM 15, TD 10, TP 10)
    auto option = std::make_unique<ueAChoix>("UE63", "Option", 4, 2.0);
    option->ajouterChoix(std::make_unique<ueSimple>("UE631", "Web", 4, 2.0, volumeHoraire {0, 10, 10, 10}));
    option->ajouterChoix(std::make_unique<ueSimple>("UE632", "IA", 4, 2.0, volumeHoraire {0, 15, 5, 5}));
    m.ajouterUE(1, std::move(option));

    // UE a choix qui contient une UE composee et une autre UE a choix -> decalages imbriques
    auto langue = std::make_unique<ueAChoix>("UE64", "Langue", 2, 1.0);
    auto ueEspagnol = std::make_unique<ueComposee>("UE641", "Espagnol", 2, 1.0);
    ueEspagnol->ajouterMatiere(ecue {"Ecrit", 1.0, volumeHoraire {0, 0, 10, 0}});
    ueEspagnol->ajouterMatiere(ecue {"Oral", 1.0, volumeHoraire {0, 0, 8, 0}});
    langue->ajouterChoix(std::move(ueEspagnol));
    auto autres = std::make_unique<ueAChoix>("UE642", "Autres langues", 2, 1.0);
    autres->ajouterChoix(std::make_unique<ueSimple>("UE6421", "Italien", 2, 1.0, volumeHoraire {0, 0, 20, 0}));
    autres->ajouterChoix(std::make_unique<ueSimple>("UE6422", "Chinois", 2, 1.0, volumeHoraire {0, 4, 16, 0}));
    langue->ajouterChoix(std::move(autres));
    m.ajouterUE(1, std::move(langue));

    // Semestre 2 : UE sans heures, comme l'UE Stage
    m.ajouterUE(2, std::make_unique<ueSimple>("STAGE", "UE Stage", 7, 6.0, volumeHoraire {}));

    affichageEcran.afficher(m);

    // Test 3 : apres retrait d'une UE, elle ne doit plus apparaitre et le total diminue
    std::cout << "\n===== Test 3 : apres retrait de UE61 =====\n";
    m.retirerUE(1, "UE61");
    affichageEcran.afficher(m);

    // Test 4 : le meme affichage dans un fichier, a ouvrir avec un editeur de texte
    std::ofstream fichier {"maquette.txt"};
    afficheurTexte affichageFichier {fichier};
    affichageFichier.afficher(m);
    std::cout << "\n===== Test 4 : affichage ecrit dans maquette.txt =====\n";
}
