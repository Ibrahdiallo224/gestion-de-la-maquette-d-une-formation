#include "semestre.h"
#include "ue.h"
#include "volumeHoraire.h"
#include <memory>
#include <string>
#include <vector>
#include <cassert>
using namespace std;


semestre::semestre(int numero): d_numero{numero}
{
}

int semestre::numero() const
{
    return d_numero;
}

int semestre::nombreUE() const
{
    return static_cast<int>(d_ues.size());
}

const ue& semestre::ueNumero(int indice) const
{
    assert (indice>=0 && indice<nombreUE());
    return *d_ues[indice];
}

void semestre::ajouterUE(std::unique_ptr< ::ue> ue)
{
    d_ues.push_back(std::move(ue));
}

void semestre::retirerUE(const std::string& code)
{
    // 1) on cherche la position de l'UE avec une boucle
    int position = -1;
    for (int i = 0; i < nombreUE(); ++i)
    {
        if (d_ues[i]->code() == code)
        {
            position = i;
            break;
        }
    }

    if (position != -1)
    {
        for (int i = position; i < nombreUE() - 1; ++i)
            d_ues[i] = std::move(d_ues[i + 1]);
        d_ues.pop_back();
    }
}

bool semestre::contientUE(const std::string& code) const
{
    for (int i = 0; i < nombreUE(); ++i)
    {
        if (d_ues[i]->code() == code)
            return true;
    }
    return false;
}


volumeHoraire semestre::heures() const
{
    volumeHoraire total;
    for (const auto& u : d_ues)
        total = total + u->heures();
    return total;
}
