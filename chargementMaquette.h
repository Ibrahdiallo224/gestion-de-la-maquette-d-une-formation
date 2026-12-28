#ifndef CHARGEMENTMAQUETTE_H
#define CHARGEMENTMAQUETTE_H

class maquette;

/**
 * Classe abstraite pour charger une maquette depuis un flot d'entrée.
 * Chaque format (CSV, JSON...) a sa propre classe fille.
 */
class chargementMaquette
{
    public:
    virtual ~chargementMaquette() = default;

    // Lit le flot et renvoie la maquette reconstruite.
    virtual maquette charger() = 0;
};

#endif // CHARGEMENTMAQUETTE_H
