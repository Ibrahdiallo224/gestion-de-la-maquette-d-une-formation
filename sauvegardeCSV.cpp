#include "sauvegardeCSV.h"
#include "semestre.h"
#include "maquette.h"
#include "ueSimple.h"
#include "ueComposee.h"
#include "ueAChoix.h"
#include "ecue.h"

const char SEPARATEUR{';'};
const int NOMBRE_DE_SEMESTRES{2};

sauvegardeCSV::sauvegardeCSV(std::ostream& ost):
    d_ost{ost}, d_numeroSemestre{0}, d_codeUEParent{}
{}

void sauvegardeCSV::sauvegarder(const maquette& m)
{
    d_ost << "FORMATION" << SEPARATEUR << m.formation() << '\n';
    d_ost << "type;semestre;code;intitule;ects;coefficient;CI;CM;TD;TP;parent\n";

    for (int numero = 1; numero <= NOMBRE_DE_SEMESTRES; ++numero)
    {
        d_numeroSemestre = numero;
        d_codeUEParent = "";
        const semestre& semestreCourant = m.semestreNumero(numero);
        for (int i = 0; i < semestreCourant.nombreUE(); ++i)
        {
            semestreCourant.ueNumero(i).accepter(*this);
        }
    }
}

void sauvegardeCSV::ecrireDebutLigneUE(const std::string& type, const ue& u)
{
    d_ost << type << SEPARATEUR
          << d_numeroSemestre << SEPARATEUR
          << u.code() << SEPARATEUR
          << u.intitule() << SEPARATEUR
          << u.ects() << SEPARATEUR
          << u.coefficient() << SEPARATEUR;
}

void sauvegardeCSV::ecrireHeures(const volumeHoraire& heures)
{
    d_ost << heures.heuresCI() << SEPARATEUR
          << heures.heuresCM() << SEPARATEUR
          << heures.heuresTD() << SEPARATEUR
          << heures.heuresTP() << SEPARATEUR;
}

void sauvegardeCSV::ecrireHeuresVides()
{
    d_ost << SEPARATEUR << SEPARATEUR << SEPARATEUR << SEPARATEUR;
}

void sauvegardeCSV::visiterUESimple(const ueSimple& u)
{
    ecrireDebutLigneUE("UE_SIMPLE", u);
    ecrireHeures(u.heures());
    d_ost << d_codeUEParent << '\n';
}

void sauvegardeCSV::visiterUEComposee(const ueComposee& u)
{
    ecrireDebutLigneUE("UE_COMPOSEE", u);
    ecrireHeuresVides();
    d_ost << d_codeUEParent << '\n';

    for (int i = 0; i < u.nombreDeMatieres(); ++i)
    {
        const ecue& matiere = u.matiere(i);
        d_ost << "ECUE" << SEPARATEUR
              << d_numeroSemestre << SEPARATEUR
              << SEPARATEUR
              << matiere.intitule() << SEPARATEUR
              << SEPARATEUR
              << matiere.coefficient() << SEPARATEUR;
        ecrireHeures(matiere.heures());
        d_ost << u.code() << '\n';
    }
}
void sauvegardeCSV::visiterUEAChoix(const ueAChoix& u)
{
    ecrireDebutLigneUE("UE_CHOIX", u);
    ecrireHeuresVides();
    d_ost << d_codeUEParent << '\n';

    std::string ancienCodeParent = d_codeUEParent;
    d_codeUEParent = u.code();
    for (int i = 0; i < u.nombreDeChoix(); ++i)
    {
        u.choix(i).accepter(*this);
    }
    d_codeUEParent = ancienCodeParent;
}
