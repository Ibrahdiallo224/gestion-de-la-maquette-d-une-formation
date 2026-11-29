#include "UE.h"
#include<iostream>
UE::UE()
{
    //ctor
}

UE::~UE()
{
    //dtor
}

/*UE_choix::UE_choix(std::string code, std::string intitule, int ECTS, double coefficicent):Ue{code, intitule, ECTS, coefficicent}, d_choix{}
{}*/

/*void UE_choix::AjouteChoix(std::unique_ptr<UE> UE)//A retenir toute UE crée pour être ajouté à ses ECTS initialisé à la valeur de celle de l'UE à choix
{
    d_tab_choix.push_back(std::move(UE));
}*/

void UE_choix::AfficheListeChoix() const// Affiche les UE
{
    for(int i{0};i<d_tab_choix.size();++i)
    {
        std::cout << d_tab_choix[i]->code<<
    }
}
