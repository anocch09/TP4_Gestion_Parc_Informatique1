# TP4 — Gestion d'un parc informatique

Projet C++17 réalisé dans le cadre du module **Programmation C avancée et complexité**.

## Fonctionnalités

- Gestion des postes de travail, serveurs et équipements réseau.
- Encapsulation, héritage et polymorphisme dynamique.
- Identifiants uniques auto-incrémentés et compteur d'instances.
- Validation des données et transitions d'état contrôlées.
- Calcul individuel et global des coûts de maintenance.
- Recherche, ajout, suppression et filtrage des équipements.
- Gestion mémoire avec `std::unique_ptr`.

## Structure

```text
TP4_CI1_ParcInformatique/
├── EtatEquipement.h / .cpp
├── Equipement.h / .cpp
├── PosteTravail.h / .cpp
├── Serveur.h / .cpp
├── EquipementReseau.h / .cpp
├── ParcInformatique.h / .cpp
├── main.cpp
├── Makefile
├── Rapport_TP.md
└── README.md
```

## Compilation et exécution

Prérequis : compilateur `g++` compatible C++17 et `make`.

```bash
make
./gestion_parc
```

Ou directement :

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic EtatEquipement.cpp Equipement.cpp PosteTravail.cpp Serveur.cpp EquipementReseau.cpp ParcInformatique.cpp main.cpp -o gestion_parc
./gestion_parc
```

Pour nettoyer les fichiers générés : `make clean`.

## Rapport

Les réponses aux questions de conception, les formules, le diagramme de classes et l'analyse de complexité se trouvent dans [`Rapport_TP.md`](Rapport_TP.md).

## Avant de remettre

Remplacer les informations d'identification dans le rapport si nécessaire. Vérifier que le dépôt GitHub contient bien les sources, le rapport et éventuellement des captures de l'exécution. Ne pas ajouter l'exécutable ni les fichiers `.o`.
