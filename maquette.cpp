#include "maquette.h"
#include "semestre.h"
#include "ue.h"
#include "volumeHoraire.h"
#include "string"
#include <cassert>

using namespace std;

maquette::maquette(const std::string& formation)
    : d_formation{formation}
{

     d_semestres.push_back(semestre{1});
     d_semestres.push_back(semestre{2});
}

string maquette::formation() const
{
    return d_formation;
}

const semestre& maquette::semestreNumero(int numero) const
{
    assert (numero == 1 || numero == 2);

    return d_semestres[numero-1];

}

void maquette::ajouterUE(int numeroSemestre, unique_ptr<ue> ue)
{
    d_semestres[numeroSemestre-1].ajouterUE(move(ue));
}

void maquette::retirerUE(int numeroSemestre, const std::string& code)
{
    d_semestres[numeroSemestre-1].retirerUE(code);
}

bool maquette::contientUE(int numeroSemestre, const std::string& code) const
{
    return d_semestres[numeroSemestre-1].contientUE(code);
}
