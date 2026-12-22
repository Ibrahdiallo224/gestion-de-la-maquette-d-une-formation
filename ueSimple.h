#ifndef UESIMPLE_H
#define UESIMPLE_H

#include<string>
#include "ue.h"
#include "volumeHoraire.h"

class ueSimple : public ue
{
public:
    ueSimple(const std::string& code, const std::string& intitule,
             int ects, double coefficient, const volumeHoraire& heures);
    volumeHoraire heures() const override;   //heures CI, CM, TD, TP de l'UE
    void accepter(visiteurUE& v) const override;
private:
    volumeHoraire d_volumeHoraire;
};

#endif // UESIMPLE_H
