# Smart Delivery

Application desktop de gestion des livraisons (C++ / Qt Widgets / Oracle), projet C++ TEK-UP 2026-2027.

Ce dépôt est le **template commun** : l'écran de connexion, la navigation, le thème et les animations sont prêts ; les cinq modules sont des pages vides que chaque membre développe.

## Aperçu

| Connexion | Accueil (administrateur) |
|---|---|
| ![Écran de connexion](docs/screenshots/login.png) | ![Page d'accueil de l'administrateur](docs/screenshots/accueil.png) |

| Page d'un module | Notification |
|---|---|
| ![Module Commandes vide](docs/screenshots/commandes.png) | ![Module Livraisons avec une notification](docs/screenshots/livraisons-notification.png) |

Le profil Livreur ne voit que le module Livraisons :

![Page d'accueil du profil Livreur](docs/screenshots/accueil-livreur.png)

Les captures montrent le template sans `config.ini`, d'où l'état « Base de données hors ligne ».

## Lancer le projet

1. Ouvrir `CMakeLists.txt` dans Qt Creator et choisir le kit **Qt 6.12.1 MinGW 64-bit**.
2. Compiler puis exécuter la cible `SmartDelivery`.
3. Se connecter avec un login de démonstration : `admin`, `dispatcher` ou `livreur`, et n'importe quel mot de passe non vide.

Modules Qt requis : Widgets, Sql, Svg, PrintSupport, Network, Charts.

> **Authentification provisoire.** `src/core/authservice.cpp` est un bouchon : le login choisit le profil et le mot de passe n'est pas vérifié. Il doit être remplacé par la requête sur `UTILISATEUR` (empreinte SHA-256) avant toute démonstration.

## Base de données

Copier `config.example.ini` en `config.ini` à la racine du projet et renseigner le compte Oracle. Sans ce fichier l'application démarre quand même et affiche « Base de données hors ligne ».

`config.ini` contient un mot de passe : il est listé dans `.gitignore` et ne doit pas être partagé.

Dans un module, utiliser la connexion commune avec des requêtes préparées :

```cpp
#include "core/database.h"

QSqlQuery query(Database::connection());
query.prepare("SELECT nom, prenom FROM CLIENT WHERE ville = :ville");
query.bindValue(":ville", ville);
query.exec();
```

## Organisation

| Dossier | Contenu |
|---|---|
| `src/core` | Connexion Oracle, session et profils, authentification |
| `src/ui` | Fenêtre, connexion, barre latérale, thème, animations |
| `src/ui/widgets` | Composants réutilisables : cartes, tuiles, notifications |
| `src/modules/<module>` | Un dossier par module ; c'est ici que chacun travaille |
| `resources` | Feuille de style `theme.qss`, icônes, police |

| Module | Responsable | Fichiers |
|---|---|---|
| Commandes | Nour Islem Ouni | `src/modules/commandes/` |
| Réclamations | Sahar Romdhani | `src/modules/reclamations/` |
| Livraisons | Eya Lamine Dit Rafrafi | `src/modules/livraisons/` |
| Clients | Ismail Farhati | `src/modules/clients/` |
| Livreurs | Mohamed Ali Youssfi | `src/modules/livreurs/` |

Les accès par profil (tableau 3 du cahier des charges) sont définis dans `Session::canAccess`.

## Développer un module

Chaque module a trois fichiers, par exemple `commandespage.h`, `commandespage.cpp` et `commandespage.ui`.

- **Interface** : ouvrir le fichier `.ui` dans Qt Designer. Il contient la zone blanche du module (recherche, boutons, tableau) ; le titre et les trois cartes sont fournis par `ModulePage`.
- **Données** : `activated()` est appelée à chaque affichage de la page. Y charger les données, puis appeler `ModulePage::activated()`.
- **Nouveaux fichiers** : les ajouter à la liste `SMART_DELIVERY_SOURCES` de `CMakeLists.txt`.

### Composants du thème

```cpp
card(0)->setNumber(128);                 // carte : compteur animé
card(2)->setNumber(12.5, 1, " %");       // 12,5 %
card(1)->setProgress(0.4);               // ligne de progression, de 0 à 1

Toast::notify(this, tr("Commande enregistrée"), Toast::Success);

Fx::shake(ui->searchEdit);               // saisie refusée
```

Styles disponibles dans Qt Designer, par propriété dynamique :

| Widget | Propriété | Valeur | Effet |
|---|---|---|---|
| `QPushButton` | `variant` | `primary` | Bouton noir principal |
| `QLabel` | `role` | `h1`, `h2` | Titres |
| `QLabel` | `role` | `muted`, `error` | Texte secondaire, message d'erreur |
| `QFrame` | nom d'objet | `card` | Carte blanche arrondie |

Les couleurs sont définies dans `resources/theme.qss` et reprises dans `src/ui/theme.h` : toute modification doit être faite aux deux endroits.

## Crédits

Police des titres : Oxanium, sous licence SIL Open Font License (`resources/fonts/OFL.txt`).
