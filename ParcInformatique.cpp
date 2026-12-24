#include "ParcInformatique.h"
#include <iostream>
#include <utility>

bool ParcInformatique::ajouterEquipement(std::unique_ptr<Equipement> equipement) {
    if (!equipement) return false;
    if (rechercherParNumeroSerie(equipement->getNumeroSerie()) != nullptr) return false;
    equipements.push_back(std::move(equipement));
    return true;
}

Equipement* ParcInformatique::rechercherParId(int id) const {
    for (const auto& equipement : equipements)
        if (equipement->getId() == id) return equipement.get();
    return nullptr;
}

Equipement* ParcInformatique::rechercherParNumeroSerie(const std::string& sn) const {
    for (const auto& equipement : equipements)
        if (equipement->getNumeroSerie() == sn) return equipement.get();
    return nullptr;
}

bool ParcInformatique::supprimerEquipement(int id) {
    for (auto it = equipements.begin(); it != equipements.end(); ++it) {
        if ((*it)->getId() == id) {
            equipements.erase(it);
            return true;
        }
    }
    return false;
}

void ParcInformatique::afficherInventaire() const {
    std::cout << "\n=== INVENTAIRE COMPLET DU PARC INFORMATIQUE ===\n";
    if (equipements.empty()) std::cout << "Aucun equipement enregistre.\n";
    for (const auto& equipement : equipements) {
        equipement->afficherInfos();
        std::cout << "------------------------------------------------------------\n";
    }
}

void ParcInformatique::afficherParEtat(EtatEquipement etat) const {
    std::cout << "\n=== INVENTAIRE : " << etatToString(etat) << " ===\n";
    bool trouve = false;
    for (const auto& equipement : equipements) {
        if (equipement->getEtat() == etat) {
            equipement->afficherInfos();
            trouve = true;
        }
    }
    if (!trouve) std::cout << "Aucun equipement dans cet etat.\n";
}

double ParcInformatique::calculerCoutTotalAcquisition() const {
    double total = 0.0;
    for (const auto& equipement : equipements) total += equipement->getPrixAchat();
    return total;
}

double ParcInformatique::calculerCoutTotalMaintenance() const {
    double total = 0.0;
    for (const auto& equipement : equipements) total += equipement->calculerCoutMaintenance();
    return total;
}

std::size_t ParcInformatique::getNombreEquipements() const { return equipements.size(); }
