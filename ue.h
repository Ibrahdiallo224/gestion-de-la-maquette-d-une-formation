#ifndef UE_H
#define UE_H

#include <string>
#include "volumeHoraire.h"
class visiteurUE;

/**
 * Unité d'enseignement : classe de base des UE simples, composées et à choix.
 * Chaque type d'UE calcule ses heures à sa façon.
 */
class ue
{
    public:
    ue(const std::string& code, const std::string& intitule, int ects, double coefficient);
    virtual ~ue() = default;

    std::string code() const;
    std::string intitule() const;
    int ects() const;
    double coefficient() const;

    // Heures de l'UE, calculées différemment selon le type d'UE.
    virtual volumeHoraire heures() const = 0;
    virtual void accepter(visiteurUE& v) const = 0;

    private:
    std::string d_code;
    std::string d_intitule;
    int d_ects;
    double d_coefficient;
};

#endif // UE_H
