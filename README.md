# 🚦 Simulateur de Carrefour & Prévention d'Interblocage (SDL2)

Simulation graphique 2D en langage C illustrant les problèmes d'**interblocage (*deadlock*)** au niveau d'un carrefour giratoire à quatre voies et leur résolution par **sémaphore POSIX** (stratégie de limitation à $N - 1$ ressources).

---

## 📋 Table des matières

- [Aperçu du projet](#-aperçu-du-projet)
- [Fonctionnement et Modélisation](#-fonctionnement-et-modélisation)
- [Architecture du code](#-architecture-du-code)
- [Prérequis et Installation](#-prérequis-et-installation)
- [Compilation et Exécution](#-compilation-et-exécution)
- [Contrôles et Utilisation](#-contrôles-et-utilisation)

---

## 🎯 Aperçu du projet

Ce projet modélise un carrefour routier sur une grille discrète de taille $10 \times 10$ cases (avec un panneau de contrôle latéral), rendu graphiquement avec **SDL2**. 

Lorsque plusieurs véhicules convergent simultanément vers la zone centrale du carrefour (l'anneau de $2 \times 2$ cases), une attente circulaire peut se produire : chaque véhicule occupe une case de l'anneau et attend la libération de la case suivante, provoquant un **interblocage complet**.

Pour résoudre ce problème, le simulateur intègre une solution basée sur les **sémaphores (`<semaphore.h>`)** limitant à **3** (soit $4 - 1$) le nombre maximal de véhicules autorisés simultanément dans la zone critique centrale.

---

## ⚙️ Fonctionnement et Modélisation

* **Grille et Zone Critique :**
  * Terrain total : grille de $10 \times 10$ cellules ($80 \times 80$ pixels par cellule, soit $800 \times 800$ px), accompagnée d'un panneau de commande de $400 \times 800$ px (fenêtre totale : $1200 \times 800$ px).
  * Zone critique (anneau central) : délimitée par les colonnes `[4, 5]` et les lignes `[4, 5]` (4 cases).
* **Gestion des Trajectoires (16 types de véhicules) :**
  * **Entrée Sud (`VOITURE_01` à `04`) :** droite, tout droit, gauche, demi-tour.
  * **Entrée Ouest (`VOITURE_05` à `08`) :** droite, tout droit, gauche, demi-tour.
  * **Entrée Nord (`VOITURE_09` à `12`) :** droite, tout droit, gauche, demi-tour.
  * **Entrée Est (`VOITURE_13` à `16`) :** droite, tout droit, gauche, demi-tour.
* **Prévention d'interblocage (Solution 1 - Sémaphore) :**
  * Un sémaphore `sem_anneau` est initialisé avec `capacite_anneau = 3` jetons.
  * Avant d'entrer dans la zone `[4..5] × [4..5]`, un véhicule effectue un `sem_trywait(&sem_anneau)`. Si aucun jeton n'est disponible, il patiente à l'entrée.
  * Dès qu'il quitte la zone critique, il libère son jeton via `sem_post(&sem_anneau)`.

---

## 🗂️ Architecture du code

```text
.
├── main.c                  # Boucle principale SDL, gestion des événements clavier/souris et scénarios
├── interface.c / .h        # Rendu graphique du terrain (herbe, routes, passages piétons, rond-point)
├── menu.c / .h             # Interface utilisateur latérale (boutons Play/Stop, vitesse, interblocages, sémaphore)
├── voiture.c / .h          # Création des véhicules, chargement des sprites et logique des 16 trajectoires
├── occupation.c / .h       # Matrice d'occupation de la grille et gestion des collisions case par case
├── solution1_semaphore.c/h # Algorithme de prévention d'interblocage par sémaphore POSIX
└── véhicule/               # Dossier contenant les sprites PNG (ex: voiture_01_haut.png, etc.)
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
gcc main.c interface.c menu.c occupation.c voiture.c solution1_semaphore.c -o simulateur -lSDL2 -lSDL2_image -lSDL2_ttf -lm -lpthread
```

Lancez ensuite la simulation depuis la racine du projet (afin que le dossier `véhicule/` soit accessible) :

```bash
./simulateur
```

---

## 🎮 Contrôles et Utilisation

### 1. Panneau de contrôle (Souris)
* **`PLAY` / `STOP`** : Démarre ou met en pause la simulation.
* **`REPLAY`** : Réinitialise complètement la grille, les véhicules et le sémaphore.
* **`-` / `+` (Vitesse)** : Ajuste la vitesse de déplacement des véhicules (de `1` à `10`).
* **`INTER 1`, `INTER 2`, `INTER 3`** : Génère automatiquement 4 véhicules convergents depuis chaque point cardinal pour provoquer un scénario d'interblocage (tout droit, virages à gauche, demi-tours).
* **`ACTIVER` / `DESACTIVER`** : Active ou désactive en temps réel la protection par sémaphore.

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
2. Cliquez sur **`DESACTIVER`** dans la section *SOLUTION 1 : SEMAPHORE*.
3. Cliquez sur **`INTER 1`** puis sur **`PLAY`** : les 4 véhicules se bloquent mutuellement au centre du rond-point.
4. Cliquez sur **`REPLAY`**, puis sur **`ACTIVER`**.
5. Relancez **`INTER 1`** puis **`PLAY`** : un véhicule attend à l'entrée de l'anneau pendant que les 3 autres traversent, évitant tout interblocage.
