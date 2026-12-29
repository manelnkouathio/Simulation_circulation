# 🚦 Simulateur de Carrefour & Gestion d'Interblocage (SDL2 / pthreads)

Simulation graphique 2D en langage C illustrant les problèmes d'**interblocage (*deadlock*)** au niveau d'un carrefour giratoire à quatre voies, leur **détection** et quatre stratégies de **prévention / évitement / correction**.

---

## 📋 Table des matières

- [Aperçu du projet](#-aperçu-du-projet)
- [Fonctionnement et Modélisation](#-fonctionnement-et-modélisation)
- [Solutions implémentées](#-solutions-implémentées)
- [Architecture du code](#-architecture-du-code)
- [Prérequis et Installation](#-prérequis-et-installation)
- [Compilation et Exécution](#-compilation-et-exécution)
- [Contrôles et Utilisation](#-contrôles-et-utilisation)
- [Scénario de démonstration recommandé](#-scénario-de-démonstration-recommandé)

---

## 🎯 Aperçu du projet

Ce projet modélise un carrefour routier sur une grille discrète de taille $10 \times 10$ cases (avec un panneau de contrôle latéral), rendu graphiquement avec **SDL2**.

Chaque véhicule actif est piloté par un **thread POSIX (`pthread`)** synchronisé avec un mutex et une variable de condition partagés (`mutex_simulation` et `cond_simulation`) cadencés par le *tick* de la boucle principale.

Lorsque plusieurs véhicules convergent simultanément vers la zone centrale du carrefour (l'anneau de $2 \times 2$ cases), une attente circulaire peut se produire : chaque véhicule occupe une case de l'anneau et attend la libération de la case suivante, provoquant un **interblocage complet**.

Le simulateur permet de :
- **Détecter** l'interblocage en temps réel à l'aide des matrices d'allocation, de requête et de disponibilité.
- **Prévenir / éviter** l'interblocage via 3 algorithmes activables à la volée (Sémaphore, Hold and Wait, Banquier adapté).
- **Corriger** un interblocage déjà survenu en faisant reculer une chaîne de véhicules bloquée.

---

## ⚙️ Fonctionnement et Modélisation

* **Grille et Zone Critique :**
  * Terrain total : grille de $10 \times 10$ cellules ($80 \times 80$ pixels par cellule, soit $800 \times 800$ px), accompagnée d'un panneau de commande de $400 \times 800$ px (fenêtre totale : $1200 \times 800$ px).
  * Zone critique (anneau central) : délimitée par les colonnes `[4, 5]` et les lignes `[4, 5]`, soit **4 quadrants** indexés par `quadrant_index()` :
    * `0` : `(4, 4)` — Nord-Ouest
    * `1` : `(5, 4)` — Nord-Est
    * `2` : `(5, 5)` — Sud-Est
    * `3` : `(4, 5)` — Sud-Ouest
* **Gestion des Trajectoires (16 types de véhicules) :**
  * **Entrée Sud (`VOITURE_01` à `04`) :** droite, tout droit, gauche, demi-tour.
  * **Entrée Ouest (`VOITURE_05` à `08`) :** droite, tout droit, gauche, demi-tour.
  * **Entrée Nord (`VOITURE_09` à `12`) :** droite, tout droit, gauche, demi-tour.
  * **Entrée Est (`VOITURE_13` à `16`) :** droite, tout droit, gauche, demi-tour.
* **Détection d'interblocage (`detection_interblocage.c`) :**
  * À chaque image, `etat_matrices_maj()` reconstruit le vecteur `dispo[4]` et les matrices `allocation[4][4]` et `requete[4][4]` à partir des positions et déplacements suivants des véhicules actifs.
  * `detecter_interblocage()` retourne `1` s'il y a au moins un véhicule dans le carrefour et que chacun demande un quadrant déjà occupé.

---

## 🛡️ Solutions implémentées

### 1. Sémaphore $N - 1$ (`solution1_semaphore.c`)
* Un sémaphore `sem_anneau` est initialisé avec `capacite_anneau = 3` jetons.
* Avant d'entrer dans la zone `[4..5] × [4..5]`, un véhicule effectue un `sem_trywait(&sem_anneau)`. Si aucun jeton n'est disponible, il patiente à l'entrée.
* Dès qu'il quitte la zone critique, il libère son jeton via `sem_post(&sem_anneau)`.

### 2. Hold and Wait (`solution2_HoldAndWait.c`)
* Chaque véhicule possède un vecteur de besoins `need[4]` indiquant les quadrants qu'il traversera.
* À l'entrée dans l'anneau, `anneau_entrer2()` vérifie que **tous** les quadrants demandés sont simultanément disponibles (`possibleSoustractionMatricielle`), puis les réserve d'un seul coup (`soustractionMatricielle`).
* Chaque quadrant est libéré dès que le véhicule le quitte via `anneau_liberer_case2()`.

### 3. Algorithme du banquier adapté (`solution3_banquier.c`)
* Avant d'autoriser un déplacement vers un quadrant du carrefour, `banquier_autorise()` simule le nouvel état global et appelle `est_sur()`.
* `est_sur()` calcule les besoins restants (`calcul_need()`) et vérifie qu'il existe un ordre permettant à tous les véhicules présents dans le carrefour de terminer. Si l'état simulé n'est pas sûr, le déplacement est refusé.

### 4. Correction d'interblocage (`solution4_correction.c`)
* Lorsque le bouton **`CORRIGER`** est cliqué, `appliquer_correction_si_demandee()` sélectionne un véhicule victime dans le carrefour et construit la chaîne des véhicules bloqués derrière lui (`construire_chaine()`).
* À chaque *tick*, `appliquer_recul_chaine()` fait reculer toute la chaîne d'une case grâce à l'historique `histo` de chaque véhicule (`deplacer_voiture_recul()`), tout en bloquant les nouvelles entrées dans le carrefour jusqu'à ce qu'il soit dégagé.

---

## 🗂️ Architecture du code

```text
.
├── main.c                      # Boucle principale SDL, gestion des événements, scénarios et threads
├── interface.c / .h            # Rendu graphique du terrain (herbe, routes, passages piétons, rond-point)
├── menu.c / .h                 # Panneau latéral (Play/Stop/Replay, vitesse, scénarios, solutions, état)
├── voiture.c / .h              # Structure Vehicule, textures PNG, création, trajectoires et recul
├── occupation.c / .h           # Grille d'occupation et coordination des déplacements avec les solutions
├── thread_vehicule.c / .h      # Primitives de synchronisation (mutex, cond) et gestion des pthreads
├── detection_interblocage.c/.h # Matrices A/Q/Dispo, quadrant_index() et détection d'interblocage
├── solution1_semaphore.c / .h  # Solution 1 : prévention par sémaphore POSIX (et anneau_contient())
├── solution2_HoldAndWait.c/.h  # Solution 2 : prévention Hold and Wait (réservation globale des besoins)
├── solution3_banquier.c / .h   # Solution 3 : évitement par algorithme du banquier adapté
├── solution4_correction.c / .h # Solution 4 : correction par recul de la chaîne bloquée
└── véhicule/                   # Dossier contenant les sprites PNG (ex: voiture_01_haut.png, etc.)
```

---

## 🛠️ Prérequis et Installation

Le projet nécessite un compilateur C (`gcc`), la bibliothèque **POSIX Threads** (`-lpthread`) ainsi que les bibliothèques **SDL2**, **SDL2_image** et **SDL2_ttf**.

### Sous Ubuntu / Debian :
```bash
sudo apt update
sudo apt install build-essential libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev fonts-ubuntu fonts-dejavu
```

> **Note concernant les polices :** Le menu charge par défaut les polices système `/usr/share/fonts/truetype/ubuntu/Ubuntu-B.ttf` et `/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf` dans `menu.c`. Assurez-vous que ces paquets sont installés ou adaptez les chemins si vous compilez sur une autre distribution.

---

## 🚀 Compilation et Exécution

Compilez l'ensemble des fichiers sources avec la commande suivante :

```bash
gcc main.c interface.c voiture.c menu.c occupation.c thread_vehicule.c detection_interblocage.c solution1_semaphore.c solution2_HoldAndWait.c solution3_banquier.c solution4_correction.c -o simulateur -lSDL2 -lSDL2_image -lSDL2_ttf -lm -lpthread
```

Lancez ensuite la simulation depuis la racine du projet (afin que le dossier `véhicule/` soit accessible) :

```bash
./simulateur
```

---

## 🎮 Contrôles et Utilisation

### 1. Panneau de contrôle (Souris)
* **`LANCEMENT ALEATOIRE`** : Active l'apparition continue et aléatoire de véhicules aux 4 entrées.
* **`PLAY` / `STOP`** : Démarre ou met en pause la simulation.
* **`REPLAY`** : Arrête les threads, réinitialise la grille, les véhicules, les solutions et la correction.
* **`-` / `+` (Vitesse)** : Ajuste la vitesse de déplacement des véhicules (de `1` à `10`).
* **`INTER 1`, `INTER 2`, `INTER 3`** : Génère automatiquement 4 véhicules convergents depuis chaque point cardinal pour provoquer un scénario d'interblocage (tout droit, virages à gauche, demi-tours).
* **`ACTIVER` / `DESACTIVER`** (Solutions 1, 2 et 3) : Active ou désactive en temps réel la stratégie de prévention ou d'évitement correspondante. Activer une solution désactive automatiquement les autres.
* **`CORRIGER`** (Solution 4) : Déclenche la procédure de correction d'un interblocage détecté en faisant reculer une chaîne de véhicules.

### 2. Ajout manuel de véhicules (Clavier - disposition AZERTY)

| Entrée | Droite | Tout droit | Gauche | Demi-tour |
| :--- | :---: | :---: | :---: | :---: |
| **Est** (col 9, lig 4) | `A` (`VOITURE_13`) | `Z` (`VOITURE_14`) | `E` (`VOITURE_15`) | `R` (`VOITURE_16`) |
| **Ouest** (col 0, lig 5) | `T` (`VOITURE_05`) | `Y` (`VOITURE_06`) | `U` (`VOITURE_08`*) | `I` (`VOITURE_07`*) |
| **Sud** (col 5, lig 9) | `O` (`VOITURE_01`) | `P` (`VOITURE_02`) | `Q` (`VOITURE_03`) | `S` (`VOITURE_04`) |
| **Nord** (col 4, lig 0) | `D` (`VOITURE_09`) | `F` (`VOITURE_10`) | `G` (`VOITURE_11`) | `H` (`VOITURE_12`) |

*\*Note : selon le mapping défini dans `main.c`, `U` instancie `VOITURE_08` (demi-tour) et `I` instancie `VOITURE_07` (gauche).*

---

## 🧪 Scénario de démonstration recommandé

1. Lancez `./simulateur`.
2. Cliquez sur **`INTER 1`** puis sur **`PLAY`** (aucune solution activée) : les 4 véhicules se bloquent mutuellement au centre et le message **`INTERBLOCAGE`** s'affiche.
3. Cliquez sur **`CORRIGER`** pour tester la **Solution 4** et voir la chaîne bloquée reculer pour débloquer le carrefour.
4. Cliquez sur **`REPLAY`**, activez **`SOLUTION 1`**, **`SOLUTION 2`** ou **`SOLUTION 3`**, puis relancez **`INTER 1`** et **`PLAY`** : la prévention / l'évitement empêche tout interblocage.
