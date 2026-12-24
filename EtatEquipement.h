#ifndef ETAT_EQUIPEMENT_H
#define ETAT_EQUIPEMENT_H

#include <string>

enum class EtatEquipement {
    EN_SERVICE,
    EN_MAINTENANCE,
    HORS_SERVICE
};

std::string etatToString(EtatEquipement etat);

#endif
