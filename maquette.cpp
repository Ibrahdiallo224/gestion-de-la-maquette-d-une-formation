#include "maquette.h"
#include "semestre.h"
#include "ue.h"
#include "volumeHoraire.h"
#include "string"

using namespace std;

maquette::maquette(const std::string& formation)
    : d_formation{formation}
{
     d_semestres.reserve(2);
}

string maquette::formation() const
{
    return d_formation;
}

semestre maquette::Semestre(int numero) const
{
    if (numero == 1 || numero == 2)

    return semestre{numero};

}

void maquette::ajouterUE(int numeroSemestre, unique_ptr<ue> ue)
{
    d_semestres[numeroSemestre].ajouterUE(move(ue));
}

void maquette::retirerUE(int numeroSemestre, const std::string& code)
{
    d_semestres[numeroSemestre].retirerUE(code);
}

bool maquette::contientUE(int numeroSemestre, const std::string& code) const
{
    return d_semestres[numeroSemestre].contientUE(code);
}
