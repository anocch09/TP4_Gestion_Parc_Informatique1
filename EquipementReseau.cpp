#include "EquipementReseau.h"
#include <iostream>
#include <stdexcept>

EquipementReseau::EquipementReseau(const std::string& numeroSerie, const std::string& marque,
                                   const std::string& modele, int anneeAcquisition, double prixAchat,
                                   int nbPorts, double debitGbps, const std::string& adresseIP)
    : Equipement(numeroSerie, marque, modele, anneeAcquisition, prixAchat),
      nbPorts(nbPorts), debitGbps(debitGbps), adresseIP(adresseIP) {
    if (nbPorts <= 0 || debitGbps <= 0.0 || adresseIP.empty())
        throw std::invalid_argument("Ports, debit et adresse IP doivent etre valides.");
}
int EquipementReseau::getNbPorts() const { return nbPorts; }
double EquipementReseau::getDebitGbps() const { return debitGbps; }
const std::string& EquipementReseau::getAdresseIP() const { return adresseIP; }
std::string EquipementReseau::getCategorie() const { return "Equipement reseau"; }

double EquipementReseau::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) return 0.0;
    return getPrixAchat() * 0.07 + (debitGbps >= 10.0 ? nbPorts * 5.0 : 0.0);
}
void EquipementReseau::afficherInfos() const {
    afficherInfosCommunes();
    std::cout << "    Details: Ports=" << nbPorts << " | Debit=" << debitGbps
              << " Gbps | IP Admin=" << adresseIP << "\n";
}
