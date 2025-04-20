# Projet Gestion de Mémoire

## Auteurs
- **Mostafa Belhadri**
- **Hugo Sonn**

## Contexte

Ce projet a été réalisé dans le cadre de l'UE **Gestion de Mémoire** à l’université. Il a pour objectif de gérer un graphe de tâches avec dépendances, en permettant :
- La lecture et l’organisation des tâches depuis un fichier `.dta`
- Le tri rapide (QuickSort) des tâches selon différents critères
- Le calcul du rang des tâches (ordonnancement topologique)
- Le calcul des marges (au plus tôt, au plus tard) et la détection du chemin critique

## Organisation

L'arborescence du projet est la suivante :

```
.
├── Makefile
├── README.md
├── data/                  # Fichiers de test au format .dta
├── draft/                 # Fichiers de brouillon
├── includes/              # Fichiers headers (.h)
├── obj/                   # Fichiers objets compilés (.o)
├── src/                   # Fichiers sources (.c)
└── projet                 # Exécutable final
```

---

## Algorithme : QuickSort

Le tri rapide est utilisé pour trier les tâches selon leur **titre** ou leur **degré d’entrée**. Voici une description simplifiée de notre implémentation :

```c
void quick_sort(list_t *L, int (*cmpFct)(void *, void *));
```

### Étapes de l’algorithme :
1. On choisit un **pivot** (la tête de la liste)
2. On partitionne les éléments dans deux listes : `precedence` et `posteriority`
3. On applique récursivement QuickSort sur ces sous-listes
4. On **recolle** les listes triées autour du pivot

Cette version respecte la structure en double chaînage et gère correctement les pointeurs `pred` et `suc`.

---

## Algorithme : Calcul du rang

Le **rang** d'une tâche représente le niveau d’ordonnancement dans le graphe.

```c
void ranking(list_t *G);
```

### Étapes :
1. On initialise un `dyn_input_degree` égal à `input_degree` pour chaque tâche
2. On place dans une file tous les jobs avec `dyn_input_degree == 0`
3. À chaque itération :
   - On attribue un `rang` aux candidats
   - On décrémente dyn_input_degree de leurs successeurs
   - On ajoute en file les successeurs devenus candidats
4. Le processus s’arrête quand tous les rangs sont distribués

Ce tri est essentiel avant de lancer le calcul des marges.

---

## Fonction `ajouter_alpha_omega()`

Afin de garantir un **unique point de départ** et **un unique point d’arrivée** dans le graphe, on ajoute deux tâches artificielles :

- `alpha` → Connectée à toutes les tâches sans prédécesseur
- `omega` → Connectée à toutes les tâches sans successeur

Cela permet d’uniformiser les calculs (notamment pour la détection du chemin critique).

---

## Modifications principales apportées au canevas :

- Ajout de la fonction `ordered_insert()` pour insérer les tâches triées automatiquement
- Réécriture complète de `quick_sort()` avec partition robuste
- Implémentation complète de `ranking()` avec gestion dynamique des dépendances
- Implémentation de `marges()` pour calculer :
  - Au plus tôt
  - Au plus tard
  - Marge totale
  - Détection des tâches critiques
- Ajout des fonctions `ajouter_alpha_omega()` pour stabiliser la structure du graphe
- Nettoyage de tous les `printf()` de débogage et commentaires obsolètes
- Création d’un `Makefile` complet avec exécution automatique via `make`

---

## Compilation

```bash
make       # Compile et exécute avec data/test-victoire.dta
make re    # Recompile entièrement
make clean # Supprime les .o
make fclean# Supprime les .o et l'exécutable
```

---

## Exemple d’utilisation

```bash
./projet data/test-victoire.dta
```

---

## Remerciements

Merci au professeur pour l'encadrement, et à mon binôme Hugo pour sa collaboration efficace sur la structure du projet.
