#ifndef EQUIPEMENT_H
#define EQUIPEMENT_H

#include "EtatEquipement.h"
#include <string>

class Equipement {
private:
    static int prochainId;
    static int nbEquipementsActifs;

    const int id;
    std::string numeroSerie;
    std::string marque;
    std::string modele;
    int anneeAcquisition;
    double prixAchat;
    EtatEquipement etat;

protected:
    void afficherInfosCommunes() const;

public:
    Equipement(const std::string& numeroSerie,
               const std::string& marque,
               const std::string& modele,
               int anneeAcquisition,
               double prixAchat);
    Equipement(const Equipement& autre);
    virtual ~Equipement();

    int getId() const;
    const std::string& getNumeroSerie() const;
    const std::string& getMarque() const;
    const std::string& getModele() const;
    int getAnneeAcquisition() const;
    double getPrixAchat() const;
    EtatEquipement getEtat() const;

    void setNumeroSerie(const std::string& numeroSerie);
    void setPrixAchat(double prixAchat);
    void changerEtat(EtatEquipement nouvelEtat);

    virtual void afficherInfos() const;
    virtual double calculerCoutMaintenance() const = 0;
    virtual std::string getCategorie() const = 0;

    static int getNbEquipementsActifs();
};

#endif
