#ifndef MAQUETTE_H_INCLUDED
#define MAQUETTE_H_INCLUDED
#include <memory>
#include <string>
#include <vector>
#include "ue.h"

class semestre;
class maquette
{
public:
     maquette(const std::string& formation);

    std::string formation() const;
    const semestre& semestreNumero(int numero) const;
    void ajouterUE(int numeroSemestre, std::unique_ptr<ue> ue);
    void retirerUE(int numeroSemestre, const std::string& code);
    bool contientUE(int numeroSemestre, const std::string& code) const;

private:
    std::string d_formation;
    std::vector <semestre> d_semestres;
};



#endif // MAQUETTE_H_INCLUDED
