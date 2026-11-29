#include "ue.h"
#include <cassert>

ue::ue(const std::string& code, const std::string& intitule, int ects, double coefficient):
    d_code{code}, d_intitule{intitule}, d_ects{ects}, d_coefficient{coefficient}
{
    assert(ects >= 0 && coefficient >= 0);
}

std::string ue::code() const
{
    return d_code;
}

std::string ue::intitule() const
{
    return d_intitule;
}

int ue::ects() const
{
    return d_ects;
}

double ue::coefficient() const
{
    return d_coefficient;
}

//UE au choix

UE_choix::UE_choix(std::string code, std::string intitule, int ECTS, double coefficicent): ue{code, intitule, ECTS, coefficicent},d_tab_choix{}
{}

void UE_choix_AjouteChoix(std::unique_ptr<ue> UE)
{

}
