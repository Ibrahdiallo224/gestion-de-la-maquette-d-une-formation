#include <iostream>
#include <string>
#include "volumeHoraire.h"
#include "semestre.h"
#include "maquette.h"
#include "ue.h"
#include "memory"
#include "ueSimple.h"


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
}
