#include "Equipement.h"
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <utility>

int Equipement::prochainId = 1;
int Equipement::nbEquipementsActifs = 0;

Equipement::Equipement(const std::string& numeroSerie,
                       const std::string& marque,
                       const std::string& modele,
                       int anneeAcquisition,
                       double prixAchat)
    : id(prochainId++), numeroSerie(numeroSerie), marque(marque), modele(modele),
      anneeAcquisition(anneeAcquisition), prixAchat(prixAchat),
      etat(EtatEquipement::EN_SERVICE) {
    if (numeroSerie.empty()) throw std::invalid_argument("Le numero de serie ne peut pas etre vide.");
    if (marque.empty() || modele.empty()) throw std::invalid_argument("La marque et le modele sont obligatoires.");
    if (anneeAcquisition < 1990) throw std::invalid_argument("L'annee d'acquisition doit etre >= 1990.");
    if (prixAchat <= 0.0) throw std::invalid_argument("Le prix d'achat doit etre strictement positif.");
    ++nbEquipementsActifs;
}

Equipement::Equipement(const Equipement& autre)
    : id(prochainId++), numeroSerie(autre.numeroSerie), marque(autre.marque),
      modele(autre.modele), anneeAcquisition(autre.anneeAcquisition),
      prixAchat(autre.prixAchat), etat(autre.etat) {
    ++nbEquipementsActifs;
}

Equipement::~Equipement() { --nbEquipementsActifs; }

int Equipement::getId() const { return id; }
const std::string& Equipement::getNumeroSerie() const { return numeroSerie; }
const std::string& Equipement::getMarque() const { return marque; }
const std::string& Equipement::getModele() const { return modele; }
int Equipement::getAnneeAcquisition() const { return anneeAcquisition; }
double Equipement::getPrixAchat() const { return prixAchat; }
EtatEquipement Equipement::getEtat() const { return etat; }

void Equipement::setNumeroSerie(const std::string& valeur) {
    if (valeur.empty()) throw std::invalid_argument("Le numero de serie ne peut pas etre vide.");
    numeroSerie = valeur;
}

void Equipement::setPrixAchat(double valeur) {
    if (valeur <= 0.0) throw std::invalid_argument("Le prix d'achat doit etre strictement positif.");
    prixAchat = valeur;
}

void Equipement::changerEtat(EtatEquipement nouvelEtat) {
    if (etat == EtatEquipement::HORS_SERVICE && nouvelEtat != EtatEquipement::HORS_SERVICE) {
        throw std::logic_error("Un equipement hors service ne peut plus etre reactive.");
    }
    etat = nouvelEtat;
}

void Equipement::afficherInfosCommunes() const {
    std::cout << "[ID #" << id << "] " << getCategorie() << " | SN: " << numeroSerie
              << " | " << marque << ' ' << modele << " (" << anneeAcquisition << ")\n"
              << "    Etat: " << etatToString(etat)
              << " | Prix achat: " << std::fixed << std::setprecision(2) << prixAchat << " DH"
              << " | Maintenance/an: " << calculerCoutMaintenance() << " DH\n";
}

void Equipement::afficherInfos() const { afficherInfosCommunes(); }
int Equipement::getNbEquipementsActifs() { return nbEquipementsActifs; }
