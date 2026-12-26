#ifndef SAUVEGARDEMAQUETTE_H
#define SAUVEGARDEMAQUETTE_H

#include "visiteurUE.h"

class maquette;

class sauvegardeMaquette : public visiteurUE
{
    public:
    virtual void sauvegarder(const maquette& m) = 0;
};

#endif // SAUVEGARDEMAQUETTE_H
