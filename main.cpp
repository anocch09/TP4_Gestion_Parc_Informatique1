#include "EquipementReseau.h"
#include "ParcInformatique.h"
#include "PosteTravail.h"
#include "Serveur.h"
#include <iomanip>
#include <iostream>
#include <memory>
#include <stdexcept>

int main() {
    try {
        ParcInformatique parc;

        auto poste1 = std::make_unique<PosteTravail>("DELL-2024-001", "Dell", "Latitude 5540", 2024, 14000.0, "Ubuntu 24.04 LTS", 64);
        const int idPoste1 = poste1->getId();
        parc.ajouterEquipement(std::move(poste1));
        parc.ajouterEquipement(std::make_unique<PosteTravail>("HP-2023-002", "HP", "EliteBook 840", 2023, 11500.0, "Windows 11", 16, "Sara"));

        auto serveur1 = std::make_unique<Serveur>("HPE-SRV-104", "HPE", "ProLiant DL380", 2023, 65000.0, 32, 8.0, true);
        const int idServeur1 = serveur1->getId();
        parc.ajouterEquipement(std::move(serveur1));
        parc.ajouterEquipement(std::make_unique<Serveur>("DELL-SRV-205", "Dell", "PowerEdge R450", 2022, 42000.0, 8, 4.0, false));

        auto reseau1 = std::make_unique<EquipementReseau>("CSCO-SW-09", "Cisco", "Catalyst 9200", 2022, 22000.0, 48, 10.0, "192.168.10.1");
        const int idReseau1 = reseau1->getId();
        parc.ajouterEquipement(std::move(reseau1));
        parc.ajouterEquipement(std::make_unique<EquipementReseau>("TP-SW-12", "TP-Link", "JetStream", 2021, 4500.0, 24, 1.0, "192.168.10.2"));

        std::cout << "Ajout avec numero de serie duplique : ";
        const bool doublonAjoute = parc.ajouterEquipement(
            std::make_unique<PosteTravail>("DELL-2024-001", "Dell", "Autre modele", 2024, 9000.0, "Windows 10", 8));
        std::cout << (doublonAjoute ? "ACCEPTE (erreur)" : "REFUSE (correct)") << "\n";

        if (auto* equipement = parc.rechercherParId(idPoste1)) {
            if (auto* poste = dynamic_cast<PosteTravail*>(equipement)) poste->affecterUtilisateur("M. Ben Abdellah");
        }
        if (auto* serveur = parc.rechercherParId(idServeur1)) serveur->changerEtat(EtatEquipement::EN_MAINTENANCE);
        if (auto* reseau = parc.rechercherParId(idReseau1)) reseau->changerEtat(EtatEquipement::HORS_SERVICE);

        parc.afficherInventaire();
        parc.afficherParEtat(EtatEquipement::EN_SERVICE);

        std::cout << "\n=== RECAPITULATIF FINANCIER ===\n";
        std::cout << std::fixed << std::setprecision(2)
                  << "Cout total d'acquisition : " << parc.calculerCoutTotalAcquisition() << " DH\n"
                  << "Cout annuel de maintenance : " << parc.calculerCoutTotalMaintenance() << " DH\n"
                  << "Equipements actifs en memoire : " << Equipement::getNbEquipementsActifs() << "\n";

        std::cout << "\nTest de la regle HORS_SERVICE : ";
        try {
            if (auto* equipement = parc.rechercherParNumeroSerie("CSCO-SW-09"))
                equipement->changerEtat(EtatEquipement::EN_SERVICE);
        } catch (const std::logic_error&) {
            std::cout << "changement refuse (correct)\n";
        }

        std::cout << "\nSuppression de l'equipement ID #" << idReseau1 << " : "
                  << (parc.supprimerEquipement(idReseau1) ? "effectuee" : "introuvable") << "\n";
        std::cout << "Equipements actifs apres suppression : " << Equipement::getNbEquipementsActifs() << "\n";
        std::cout << "Equipements dans le parc : " << parc.getNombreEquipements() << "\n";

        std::cout << "\n=== TESTS TERMINES ===\n";
    } catch (const std::exception& erreur) {
        std::cerr << "Erreur : " << erreur.what() << '\n';
        return 1;
    }
    return 0;
}
