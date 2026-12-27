#ifndef AFFICHEURTEXTE_H
#define AFFICHEURTEXTE_H

#include <ostream>
#include <string>
#include "afficheur.h"

class semestre;
class ue;
class ecue;
class volumeHoraire;

/**
 * Affichage d'une maquette en texte simple, sans chercher a aligner.
 * Les ECUE d'une UE composee et les UE d'une UE a choix sont decalees sous leur UE.
 */
 class afficheurTexte : public afficheur
{
public:
    // Construit un afficheur qui ecrit dans le flot sortie (ecran, fichier...).
    afficheurTexte(std::ostream& sortie);

    void afficher(const maquette& m) override;

    void visiterUESimple(const ueSimple& u) override;
    void visiterUEComposee(const ueComposee& u) override;
    void visiterUEAChoix(const ueAChoix& u) override;

private:
    static constexpr int NOMBRE_SEMESTRES {2};
    static inline const std::string DECALAGE {"    "};

    std::ostream& d_sortie;
    int d_niveau;   // profondeur d'imbrication, pour decaler les UE contenues dans une UE a choix

    void afficherSemestre(const semestre& s);
    void afficherInformationsUE(const ue& u, const std::string& type);
    void afficherECUE(const ecue& matiere);
    void afficherHeures(const volumeHoraire& heures);
    void decaler();
};

#endif // AFFICHEURTEXTE_H
