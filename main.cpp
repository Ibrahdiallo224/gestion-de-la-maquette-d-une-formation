#include <iostream>
#include <string>
#include "volumeHoraire.h"
#include "ecue.h"
#include "ueComposee.h"


using namespace std;
void afficher(const std::string& nom, const volumeHoraire& heures)
{
    std::cout << nom << " : "
              << "CI=" << heures.heuresCI() << " "
              << "CM=" << heures.heuresCM() << " "
              << "TD=" << heures.heuresTD() << " "
              << "TP=" << heures.heuresTP() << "\n";
}
void afficher(const ecue& matiere)
{
    cout << "ECUE " << matiere.intitule()
        << " (coefficient " << matiere.coefficient() << ")\n";
    afficher("  Heures", matiere.heures());
}

void afficher(const ueComposee& u)
{
    cout << "UE " << u.code() << " - " << u.intitule()
        << " (ECTS " << u.ects() << ", coefficient " << u.coefficient() << ")\n";
    afficher("  Heures", u.heures());
}
void testEcueEtueComposee()
{

    ecue algo{"Algorithmique", 1.5, volumeHoraire{1, 10, 12, 6}};
    ecue reseaux{"Reseaux", 2.0, volumeHoraire{2, 20, 8, 4}};
    ecue vide{"Matiere vide", 0.0, volumeHoraire{}};
    afficher(algo);
    afficher(reseaux);
    afficher(vide);

    cout << "\n--- Test de ueComposee ---\n";
    ueComposee uecomp{"UE101", "Informatique", 6, 2.5};
    cout << "UE sans matiere :\n";
    afficher(uecomp);

    uecomp.ajouterMatiere(algo);
    cout << "\nApres ajout de Algorithmique (attendu : CI=1 CM=10 TD=12 TP=6) :\n";
    afficher(uecomp);

    uecomp.ajouterMatiere(reseaux);
    cout << "\nApres ajout de Reseaux (attendu : CI=3 CM=30 TD=20 TP=10) :\n";
    afficher(uecomp);

    uecomp.ajouterMatiere(vide);
    cout << "\nApres ajout de la matiere vide (attendu : inchange) :\n";
    afficher(uecomp);

    cout << "\nVia une reference vers ue :\n";
     const ue& base = uecomp;
    afficher("  Heures", base.heures());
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
    testEcueEtueComposee();
}
