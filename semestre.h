#ifndef SEMESTRE_H_INCLUDED
#define SEMESTRE_H_INCLUDED
#include <memory>
#include <string>
#include <vector>
#include "ue.h"
#include "volumeHoraire.h"

class semestre
{
public:
    semestre(int numero);

    int numero() const;
    int nombreUE() const;
     const ue& ueNumero(int indice) const;
    void ajouterUE(std::unique_ptr<ue> ue);
    void retirerUE(const std::string& code);
    bool contientUE(const std::string& code) const;
    volumeHoraire heures() const;

private:
    int d_numero;
    std::vector<std::unique_ptr<ue> > d_ues;
};

#endif // SEMESTRE_H_INCLUDED
