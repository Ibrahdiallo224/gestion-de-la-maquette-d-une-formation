#ifndef AFFICHEUR_H
#define AFFICHEUR_H

#include "visiteurUE.h"

class maquette;

/**
   * Classe de base des affichages d'une maquette (texte, HTML...).
   * C'est un visiteur : chaque UE appelle la methode visiter qui correspond a son type.
*/
class afficheur : public visiteurUE
{
public:
    // Affiche toute la maquette : la formation, puis chaque semestre et ses UE.
    virtual void afficher(const maquette& m) = 0;
};

#endif // AFFICHEUR_H
