#ifndef UE_H
#define UE_H

#include <string>
#include "volumeHoraire.h"
#include<memory>
#include<vector>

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

    private:
    std::string d_code;
    std::string d_intitule;
    int d_ects;
    double d_coefficient;
};


/**
 * Unité d'enseignement au choix : classe dérivé de UE
 */
class UE_choix : public ue
{
    public:
    UE_choix(std::string code, std::string intitule, int ECTS, double coefficicent);
    ///*VolumeHoraire renverra le volume horaire max fait à partir du tableu de choix
    ///*Ajoute une UE dans d_tab_choix
    void AjouteChoix(std::unique_ptr<ue> UE);

    ///Supprimer UE
    void SupprimerUEchoix(int code);
    ///Modifier UE
    void ModifierUEchoix(int code);
    ///Affiche liste UE
    void AfficheListeChoix() const;
    private:
        ///*volume horaire hérité de UE abstract
        std::vector<std::unique_ptr<ue>> d_tab_choix;

};
#endif // UE_H
