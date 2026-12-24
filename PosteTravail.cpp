#include "PosteTravail.h"
#include <iostream>
#include <stdexcept>

PosteTravail::PosteTravail(const std::string& numeroSerie, const std::string& marque,
                           const std::string& modele, int anneeAcquisition, double prixAchat,
                           const std::string& os, int ramGo, const std::string& utilisateur)
    : Equipement(numeroSerie, marque, modele, anneeAcquisition, prixAchat),
      os(os), ramGo(ramGo), utilisateur(utilisateur) {
    if (os.empty()) throw std::invalid_argument("Le systeme d'exploitation est obligatoire.");
    if (ramGo <= 0) throw std::invalid_argument("La RAM doit etre strictement positive.");
}

void PosteTravail::affecterUtilisateur(const std::string& nom) {
    if (nom.empty()) throw std::invalid_argument("Le nom de l'utilisateur ne peut pas etre vide.");
    utilisateur = nom;
}
const std::string& PosteTravail::getOs() const { return os; }
int PosteTravail::getRamGo() const { return ramGo; }
const std::string& PosteTravail::getUtilisateur() const { return utilisateur; }
std::string PosteTravail::getCategorie() const { return "Poste de travail"; }

double PosteTravail::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) return 0.0;
    return getPrixAchat() * 0.05 + (ramGo > 32 ? 25.0 : 0.0);
}

void PosteTravail::afficherInfos() const {
    afficherInfosCommunes();
    std::cout << "    Details: OS=" << os << " | RAM=" << ramGo
              << " Go | Utilisateur=" << utilisateur << "\n";
}
