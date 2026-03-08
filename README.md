# 🔥 Simulateur de Feu de Forêt

Simulation d'incendie de forêt en C++ avec la bibliothèque **Grapic**.  
Projet réalisé dans le cadre d'un mini-projet universitaire.

---

## Aperçu

| Menu | Simulation |
|------|------------|
| ![Menu](Capture%20application%20(menu).png) | ![Simulation](Capture%20application.png) |

---

## Fonctionnement

La forêt est générée aléatoirement à chaque lancement. Un feu se déclenche automatiquement à un endroit aléatoire et se propage selon les règles suivantes :

- 🌲 **Arbre** + feu voisin → prend feu (sauf si une case eau est adjacente)
- 🔥 **Feu** → devient de la cendre après propagation
- ⬜ **Cendre** → devient une case vide
- 💧 **Eau** → protège les arbres adjacents du feu

---

## Modes de jeu

### 👁️ Observateur
Aucune interaction possible. La simulation se déroule automatiquement et on peut observer l'évolution du feu ainsi que les statistiques en temps réel.

### 🎮 Joueur
- **Clic gauche** sur une case pour déclencher un feu à cet endroit
- Objectif : limiter la propagation
- À la fin (plus aucun feu), le résultat est affiché :
  - ✅ **Gagné** : il reste plus d'un quart des arbres du départ
  - ❌ **Perdu** : trop d'arbres ont brûlé

---

## Statistiques affichées

- Nombre d'arbres au départ
- Nombre d'arbres restants (en temps réel)
- Nombre d'arbres brûlés

---

## Structure du code

| Élément | Description |
|--------|-------------|
| `struct Position` | Coordonnées x, y d'une cellule |
| `struct Cellule` | Une case de la grille (type + position) |
| `struct Carte` | La grille complète |
| `enum TypeCase` | `ARBRE`, `FEU`, `CENDRE`, `VIDE`, `EAU` |
| `enum EtatJeu` | `MENU`, `OBSERVATEUR`, `JOUEUR` |
| `ZoneEau()` | Crée une zone d'eau de taille prédéfinie |
| `VoisinEnFeu()` | Vérifie si une case voisine est en feu |
| `VoisinEnEau()` | Vérifie si une case voisine est de l'eau |
| `init()` | Initialise la carte, les zones d'eau, et déclenche un feu aléatoire |
| `draw()` | Affiche la carte et les informations |
| `update()` | Propage le feu selon les règles (1 update/seconde) |
| `action()` | Gère les clics souris et les transitions d'état |

---

## Dépendances

- [Grapic](https://ensip.gitlab.io/pages-info/cours/2a/informatique/tp_feuforet.html) — bibliothèque graphique utilisée pour l'affichage

---

## Compilation

```bash
# Adapter selon votre environnement Grapic
g++ MiniProjet.cpp -o feu_foret -lGrapic
```

> ⚠️ La bibliothèque Grapic doit être installée et configurée au préalable.

---

## Auteur

**Daclin Camille** — `p2210064`
