#include "afficheurTexte.h"
#include "maquette.h"
#include "semestre.h"
#include "ue.h"
#include "ueSimple.h"
#include "ueComposee.h"
#include "ueAChoix.h"
#include "ecue.h"
#include "volumeHoraire.h"

#include <string>

afficheurTexte::afficheurTexte(std::ostream& sortie) : d_sortie{sortie}, d_niveau{0}
{}

void afficheurTexte::afficher(const maquette& m)
{
    d_sortie << "Maquette : " << m.formation() << '\n';
    for (int numero {1}; numero <= NOMBRE_SEMESTRES; ++numero)
    {
        afficherSemestre(m.semestreNumero(numero));
    }
}

void afficheurTexte::afficherSemestre(const semestre& s)
{
    d_sortie << '\n' << "Semestre " << s.numero() << '\n';
    int totalECTS {0};
    for (int i {0}; i < s.nombreUE(); ++i)
    {
        const ue& u {s.ueNumero(i)};
        u.accepter(*this);
        totalECTS += u.ects();
    }
    d_sortie << "Total semestre " << s.numero() << " : " << totalECTS << " ECTS, ";
    afficherHeures(s.heures());
    d_sortie << '\n';
}

void afficheurTexte::visiterUESimple(const ueSimple& u)
{
    afficherInformationsUE(u, "");
}

void afficheurTexte::visiterUEComposee(const ueComposee& u)
{
    afficherInformationsUE(u, " (UE composee)");
    ++d_niveau;
    for (int i {0}; i < u.nombreDeMatieres(); ++i)
    {
        afficherECUE(u.matiere(i));
    }
    --d_niveau;
}

void afficheurTexte::visiterUEAChoix(const ueAChoix& u)
{
    afficherInformationsUE(u, " (UE a choix)");
    ++d_niveau;
    decaler();
    d_sortie << "au choix :" << '\n';
    for (int i {0}; i < u.nombreDeChoix(); ++i)
    {
        if (i > 0)
        {
            decaler();
            d_sortie << "OU" << '\n';
        }
        u.choix(i).accepter(*this);
    }
    --d_niveau;
}

void afficheurTexte::afficherInformationsUE(const ue& u, const std::string& type)
{
    decaler();
    d_sortie << u.code() << ' ' << u.intitule() << type << " : "
             << u.ects() << " ECTS, coefficient " << u.coefficient() << ", ";
    afficherHeures(u.heures());
    d_sortie << '\n';
}

void afficheurTexte::afficherECUE(const ecue& matiere)
{
    decaler();
    d_sortie << matiere.intitule() << " : coefficient " << matiere.coefficient() << ", ";
    afficherHeures(matiere.heures());
    d_sortie << '\n';
}

void afficheurTexte::afficherHeures(const volumeHoraire& heures)
{
    d_sortie << "CI " << heures.heuresCI() << ", CM " << heures.heuresCM()
             << ", TD " << heures.heuresTD() << ", TP " << heures.heuresTP();
}

void afficheurTexte::decaler()
{
    for (int i {0}; i < d_niveau; ++i)
    {
        d_sortie << DECALAGE;
    }
}
