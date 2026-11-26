#ifndef VOLUMEHORAIRE_H
#define VOLUMEHORAIRE_H

/**
 *  Nombre d'heures d'enseignement par type : cours intégrés (CI),
 *        cours magistraux (CM), travaux dirigés (TD) et travaux pratiques (TP).
 *
 * Les calculs ne modifient pas l'objet : ils renvoient un nouveau volumeHoraire.
 */
class volumeHoraire
{
    public:
     volumeHoraire(int heuresCI = 0, int heuresCM = 0, int heuresTD = 0, int heuresTP = 0);
     int heuresCI() const;
     int heuresCM() const;
     int heuresTD() const;
     int heuresTP() const;

     // Somme type par type, utilisée pour les heures d'une UE composée.
    volumeHoraire operator+(const volumeHoraire& autre) const;

    // Maximum type par type, utilisé pour les heures d'une UE à choix.
    volumeHoraire maximumParType(const volumeHoraire& autre) const;

    private:
    int d_heuresCI;
    int d_heuresCM;
    int d_heuresTD;
    int d_heuresTP;
};

#endif // VOLUMEHORAIRE_H
