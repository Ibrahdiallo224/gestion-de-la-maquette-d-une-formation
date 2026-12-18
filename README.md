# Gestion de la maquette d'une formation

Projet de Qualité de programmation, L3 MIAGE, Université de Haute-Alsace (2026-2027).

Le programme permet de gérer la maquette d'une formation : ses deux semestres, et les unités d'enseignement (UE) de chaque semestre avec leurs crédits ECTS, leurs coefficients et leurs heures (CI, CM, TD, TP).

## État d'avancement (première version)

**Fait :**
- `volumeHoraire` : les heures CI, CM, TD et TP, avec leur somme et leur maximum par type
- `ue` : classe abstraite commune à toutes les UE
- `ueSimple` : UE avec ses propres heures
- `ecue` : matière d'une UE composée
- `ueComposee` : UE dont les heures sont la somme de celles de ses matières
- `ueAChoix` : UE dont les heures sont le maximum, par type, de celles des UE proposées
- les tests unitaires de toutes ces classes (13 tests, tous réussis)

**À faire :** `semestre`, `maquette`, la lecture et l'écriture d'une maquette dans un fichier, l'affichage en texte et en HTML, et le menu.

## Ouvrir le projet

Le dépôt contient deux projets Code::Blocks, à la racine :

| Projet | Rôle |
|---|---|
| `gestion-de-la-maquette-d-une-formation.cbp` | le programme |
| `tests.cbp` | les tests unitaires (doctest) |

Pour lancer les tests : ouvrir `tests.cbp` dans Code::Blocks et appuyer sur F9.

## Conception

Le diagramme de classes est dans `docs/diagramme_classes.png`.

- `ue` est une classe abstraite : chaque type d'UE redéfinit `heures()` à sa façon (polymorphisme).
- Une UE à choix contient d'autres UE, y compris d'autres UE à choix.
- Les heures sont regroupées dans `volumeHoraire`, pour écrire les calculs une seule fois.
- Une `ecue` n'hérite pas de `ue` : elle n'a ni code ni crédits ECTS, et une UE composée contient des matières sans en être une.

## Organisation du dépôt

- Le code et les tests sont à la racine du projet.
- Chaque classe a son fichier de test `test<NomDeLaClasse>.cpp`, ajouté uniquement à `tests.cbp`.
- Chaque membre travaille sur sa branche, et le travail rejoint `main` par une Pull Request.

## Équipe

| Membre | Travail |
|---|---|
| Ibrahima Diallo | `volumeHoraire`, `ue`, mise en place du projet et des tests |
| Babacar Sylla | `ueSimple` et ses tests |
| Fatoumata Bailo Sall | `ecue`, `ueComposee` et leurs tests |
| [Theo Quain] | `ueAChoix` et ses tests |
