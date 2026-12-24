#include "Serveur.h"
#include <iostream>
#include <stdexcept>

Serveur::Serveur(const std::string& numeroSerie, const std::string& marque,
                 const std::string& modele, int anneeAcquisition, double prixAchat,
                 int nbCoeurs, double stockageTo, bool estVirtualise)
    : Equipement(numeroSerie, marque, modele, anneeAcquisition, prixAchat),
      nbCoeurs(nbCoeurs), stockageTo(stockageTo), estVirtualise(estVirtualise) {
    if (nbCoeurs <= 0 || stockageTo <= 0.0)
        throw std::invalid_argument("Le nombre de coeurs et le stockage doivent etre positifs.");
}
int Serveur::getNbCoeurs() const { return nbCoeurs; }
double Serveur::getStockageTo() const { return stockageTo; }
bool Serveur::getEstVirtualise() const { return estVirtualise; }
std::string Serveur::getCategorie() const { return "Serveur"; }

double Serveur::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) return 0.0;
    return getPrixAchat() * 0.10 + (nbCoeurs > 16 ? (nbCoeurs - 16) * 15.0 : 0.0);
}
void Serveur::afficherInfos() const {
    afficherInfosCommunes();
    std::cout << "    Details: CPU=" << nbCoeurs << " coeurs | Stockage=" << stockageTo
              << " To | Virtualise=" << (estVirtualise ? "Oui" : "Non") << "\n";
}
