#include "volumeHoraire.h"
#include <algorithm>
#include <cassert>

volumeHoraire::volumeHoraire(int heuresCI, int heuresCM, int heuresTD, int heuresTP):
    d_heuresCI{heuresCI}, d_heuresCM{heuresCM}, d_heuresTD{heuresTD}, d_heuresTP{heuresTP}
{
    // pour s'assurer que les heures entrées sont positives
    assert(heuresCI >= 0 && heuresCM >= 0 && heuresTD >= 0 && heuresTP >= 0);
}
int volumeHoraire::heuresCI() const
{
    return d_heuresCI;
}
int volumeHoraire::heuresCM() const
{
     return d_heuresCM;
}
int volumeHoraire::heuresTD() const
{
     return d_heuresTD;
}
int volumeHoraire::heuresTP() const
{
    return d_heuresTP;
}
volumeHoraire volumeHoraire::operator+(const volumeHoraire& autre) const
{
    return volumeHoraire{d_heuresCI + autre.d_heuresCI,
                         d_heuresCM + autre.d_heuresCM,
                         d_heuresTD + autre.d_heuresTD,
                         d_heuresTP + autre.d_heuresTP};
}
volumeHoraire volumeHoraire::maximumParType(const volumeHoraire& autre) const
{
    return volumeHoraire{std::max(d_heuresCI, autre.d_heuresCI),
                         std::max(d_heuresCM, autre.d_heuresCM),
                         std::max(d_heuresTD, autre.d_heuresTD),
                         std::max(d_heuresTP, autre.d_heuresTP)};
}
