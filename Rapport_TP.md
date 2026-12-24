# Rapport TP4 — Gestion d'un parc informatique

**Module :** Programmation C avancée et complexité  
**Niveau :** CI 1 — **Année universitaire :** 2026–2027  
**Langage :** C++17

> À compléter avant le dépôt : nom(s) des étudiants, groupe et date.

## Partie 1 — Analyse et modélisation

### 1.1 Comparaison entre C modulaire et C++ objet

**a) Représentation en C.** En C, on pourrait utiliser une structure `Equipement` contenant un champ `type` et une union regroupant les données propres au poste, au serveur ou au matériel réseau. Il faudrait toujours vérifier manuellement que le champ `type` correspond au membre de l'union utilisé. Une erreur peut provoquer une lecture incohérente de la mémoire. Des structures séparées évitent une partie de ce risque, mais compliquent le stockage commun et obligent à multiplier les fonctions de traitement.

**b) Calcul de maintenance en C.** Une fonction pourrait recevoir une structure et utiliser `switch(type)` pour appliquer la formule correspondante. L'ajout d'un onduleur imposerait de modifier cette fonction, d'ajouter un cas et de vérifier les autres traitements qui utilisent le type.

**c) Encapsulation en C++.** Les attributs privés ne peuvent pas être modifiés directement depuis le programme principal. La méthode `changerEtat` centralise la règle interdisant de réactiver un équipement réformé. En C, une structure publique permettrait plus facilement une affectation directe qui contourne cette règle.

### 1.2 Classes et responsabilités

| Classe | Responsabilité | Attributs principaux | Méthodes principales |
|---|---|---|---|
| `Equipement` | Données et règles communes | id, numéro de série, marque, modèle, année, prix, état | getters, setters contrôlés, `changerEtat`, `afficherInfos`, méthodes virtuelles |
| `PosteTravail` | Spécialisation poste utilisateur | OS, RAM, utilisateur | `affecterUtilisateur`, calcul maintenance, affichage |
| `Serveur` | Spécialisation serveur | nombre de cœurs, stockage, virtualisation | calcul maintenance, affichage |
| `EquipementReseau` | Spécialisation réseau | ports, débit, adresse IP | calcul maintenance, affichage |
| `ParcInformatique` | Gestion de la collection | vecteur de pointeurs intelligents | ajout, recherche, suppression, inventaire, totaux |

### 1.3 Diagramme simplifié

```text
                       Equipement (abstraite)
                    /          |             \
                   /           |              \
          PosteTravail       Serveur      EquipementReseau
                   \           |              /
                    \          |             /
                     ParcInformatique
                (possède des unique_ptr<Equipement>)
```

`PosteTravail`, `Serveur` et `EquipementReseau` héritent publiquement de `Equipement`. `ParcInformatique` possède les équipements via `std::unique_ptr`, ce qui exprime une relation de composition et automatise leur destruction.

## Partie 2 — Classes et encapsulation

### 2.1 Énumération

`EtatEquipement` est une énumération fortement typée à trois valeurs. La fonction `etatToString` convertit chaque valeur en libellé lisible.

### 2.2 Classe `Equipement`

Les attributs sont privés. Les getters sont `const`, car ils ne modifient pas l'objet. Les chaînes sont retournées par référence constante pour éviter une copie. Le prix doit être strictement positif et le numéro de série non vide. `changerEtat` refuse toute transition depuis `HORS_SERVICE` vers un autre état en levant `std::logic_error`.

### 2.3 Absence de `setId`

L'identifiant est un invariant de classe : il est attribué une seule fois par le constructeur et doit rester unique pendant toute la vie de l'objet. Un mutateur public permettrait de créer des doublons ou de rendre les recherches incohérentes. L'attribut est donc constant et ne possède aucun setter.

## Partie 3 — Constructeurs, destructeurs et cycle de vie

### 3.1 Attributs statiques

`prochainId` génère les identifiants à partir de 1. `nbEquipementsActifs` compte les objets construits et non encore détruits. `getNbEquipementsActifs()` permet de consulter ce compteur sans instance.

### 3.2 Constructeur de copie

Le constructeur de copie copie les données métier, mais attribue un nouvel identifiant à la copie. Deux objets distincts ne partagent donc jamais le même identifiant.

### 3.3 Destructeur

Le destructeur décrémente le compteur. Les objets possédés par le parc sont gérés par `std::unique_ptr` et sont détruits automatiquement lors de leur suppression ou à la destruction du parc.

### 3.4 Liste d'initialisation

La liste d'initialisation construit directement les membres avant l'exécution du corps du constructeur. Une affectation dans le corps ferait d'abord construire les membres, puis les réaffecter. Elle est obligatoire pour initialiser un membre `const` ou une référence, et pour appeler le constructeur d'une classe de base qui ne possède pas de constructeur par défaut.

## Partie 4 — Héritage

Les trois classes dérivées héritent publiquement de `Equipement`. Leurs constructeurs appellent explicitement le constructeur de la classe mère dans leur liste d'initialisation. Elles redéfinissent `afficherInfos`, `calculerCoutMaintenance` et `getCategorie`.

### Formules de maintenance

- **Poste de travail :** `5 % × prixAchat`, avec une majoration de 25 € si `ramGo > 32`.
- **Serveur :** `10 % × prixAchat`, avec une majoration de 15 € par cœur au-delà de 16.
- **Équipement réseau :** `7 % × prixAchat`, avec une majoration de 5 € par port si `debitGbps >= 10`.
- **Hors service :** coût nul dans les trois catégories.

**Rôle de `protected`.** Un membre `protected` est accessible dans la classe et ses classes dérivées, mais pas depuis le programme extérieur. Il est souvent préférable de garder les attributs `private` pour protéger les invariants et de fournir des accesseurs contrôlés. Mettre tous les attributs en `protected` permettrait aux classes dérivées de modifier directement l'état interne de la classe mère.

## Partie 5 — Polymorphisme et gestionnaire

### 5.1 Classe abstraite

`Equipement` est abstraite grâce aux méthodes virtuelles pures `calculerCoutMaintenance` et `getCategorie`. `afficherInfos` est virtuelle et les méthodes redéfinies portent `override`. Son destructeur est virtuel.

### 5.2 Destructeur virtuel

Si un objet `Serveur` était détruit via un pointeur `Equipement*` sans destructeur virtuel dans la base, le comportement serait indéfini en C++. Le destructeur dérivé pourrait ne pas être appelé correctement, ce qui compromet la libération des ressources.

### 5.3 `ParcInformatique`

Le parc stocke des `std::unique_ptr<Equipement>` dans un `std::vector`. Il vérifie l'unicité du numéro de série, recherche par identifiant ou numéro de série, supprime par identifiant, affiche tout ou filtre par état, et calcule les deux totaux financiers. Les appels aux méthodes virtuelles déclenchent automatiquement le comportement de la classe réelle.

### 5.4 Principe Ouvert/Fermé

Pour ajouter une classe `ImprimanteReseau`, il suffit de créer une nouvelle classe dérivée qui implémente les méthodes virtuelles et ses règles propres. Le gestionnaire conserve des pointeurs vers `Equipement` et n'a pas besoin d'être modifié, à condition que les nouvelles opérations utilisent l'interface commune.

## Partie 6 — Tests, complexité et synthèse

### 6.1 Scénario de validation

Le programme principal crée six équipements (deux de chaque catégorie), tente un doublon de numéro de série, affecte un utilisateur après recherche par ID, met un serveur en maintenance, réforme un équipement réseau, affiche les inventaires et les totaux, puis supprime un équipement et contrôle le compteur d'objets.

### 6.2 Complexité avec `std::vector`

Soit `n` le nombre d'équipements :

| Opération | Pire cas | Justification |
|---|---:|---|
| `ajouterEquipement` | O(n) | recherche du numéro de série avant insertion ; insertion amortie O(1) |
| `rechercherParId` | O(n) | parcours linéaire |
| `supprimerEquipement` | O(n) | recherche puis décalage des éléments du vecteur |
| `calculerCoutTotalMaintenance` | O(n) | parcours de tous les équipements |

Pour un parc de 500 000 éléments avec des recherches fréquentes par identifiant, `std::unordered_map<int, ...>` est adapté : recherche en O(1) en moyenne et O(n) dans le pire cas. Une `std::map` donnerait O(log n) garanti. L'appel virtuel via la vtable a un coût constant O(1) par appel ; le parcours de la collection reste O(n). Le coût de dispatch ne change donc pas la complexité du parcours complet.

### 6.3 Synthèse comparative (15–20 lignes maximum)

L'approche C modulaire sépare les données et les fonctions dans plusieurs modules. Cette organisation est possible, mais les structures restent facilement modifiables par les fonctions qui y accèdent. En C++, l'encapsulation protège les attributs et centralise les règles de validation. Le code devient plus lisible parce que chaque classe regroupe les données et les opérations qui leur correspondent. L'héritage évite de répéter les caractéristiques communes aux équipements. Le polymorphisme permet de traiter plusieurs catégories à travers une interface unique. En C, l'ajout d'un nouveau type demande souvent de modifier plusieurs conditions `switch`. En C++, une nouvelle classe dérivée peut étendre le système sans modifier le gestionnaire. Pour la mémoire, une gestion manuelle en C exige de suivre les allocations et les libérations. Ici, `std::unique_ptr` automatise la durée de vie des objets et réduit les risques de fuite. Le C++ demande toutefois une conception initiale plus rigoureuse. Pour ce projet évolutif, l'approche orientée objet apporte donc une meilleure protection des données, une meilleure extensibilité et une maintenance plus simple.

## Résultats de compilation et d'exécution

Commande de compilation :

```bash
make clean && make
./gestion_parc
```

La compilation utilise `-std=c++17 -Wall -Wextra -Wpedantic`. Le scénario d'exécution est automatisé dans `main.cpp`.
