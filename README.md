# Approximation de Pi par la méthode de Monte-Carlo via Sockets UNIX

## 1. Présentation du projet

Ce projet propose une implémentation en langage C d'un algorithme d'estimation du nombre Pi (π) utilisant la méthode de Monte-Carlo. L'architecture logicielle repose sur une approche multiprocessus (fork) où la communication inter-processus (IPC) est assurée par des sockets UNIX anonymes (socketpair).

L'objectif est double : démontrer la convergence stochastique vers Pi et illustrer la programmation système sous environnement POSIX.

## 2. Fondements Mathématiques

### 2.1 La méthode de Monte-Carlo

La méthode de Monte-Carlo est une classe d'algorithmes informatiques qui s'appuient sur l'échantillonnage aléatoire répété pour obtenir des résultats numériques. Dans ce contexte précis, nous utilisons un problème géométrique simple pour approximer une constante.

### 2.2 Démonstration géométrique

Considérons un carré de côté $c = 2$.
L'aire de ce carré est donnée par :
$$A_{carre} = c^2 = 2^2 = 4$$

Inscrivons dans ce carré un disque de rayon $r = 1$.
L'aire de ce disque est donnée par :
$$A_{disque} = \pi \times r^2 = \pi \times 1^2 = \pi$$

Si nous tirons aléatoirement $N$ points uniformément répartis dans le carré, la probabilité $P$ qu'un point tombe à l'intérieur du disque est égale au rapport des aires :
$$P = \frac{A_{disque}}{A_{carre}} = \frac{\pi}{4}$$

### 2.3 Estimation statistique

Soit $M$ le nombre de points tombant à l'intérieur du disque (c'est-à-dire satisfaisant la condition $x^2 + y^2 \leq 1$) et $N$ le nombre total de points tirés.
D'après la loi des grands nombres, lorsque $N$ tend vers l'infini, la fréquence empirique $M/N$ converge vers la probabilité théorique $P$.

Nous avons donc la relation asymptotique suivante :
$$\frac{M}{N} \approx \frac{\pi}{4}$$

Ce qui nous permet d'isoler $\pi$ :
$$\pi \approx 4 \times \frac{M}{N}$$

C'est cette formule qui est implémentée dans la boucle principale du programme.

## 3. Architecture Technique et Sockets

Le programme ne s'exécute pas de manière séquentielle classique, mais utilise le parallélisme de processus.

### 3.1 Création de processus (Fork)

L'appel système `fork()` est utilisé pour dupliquer le processus courant.
* **Le processus Père (Processus "Pi")** : Il est chargé de la logique mathématique. Il comptabilise les points et calcule l'estimation.
* **Le processus Fils (Processus "Tirage")** : Il agit comme un serveur de nombres aléatoires. Son rôle unique est de générer des flottants et de les servir à la demande.

### 3.2 Communication par Sockets (socketpair)

La communication entre le père et le fils est établie via `socketpair()`. Contrairement aux pipes traditionnels qui sont unidirectionnels, `socketpair()` crée une paire de descripteurs de fichiers connectés et bidirectionnels (Full Duplex) dans le domaine `AF_UNIX`.

Le flux de données est le suivant :
1.  Le Père envoie un signal (un octet) sur le socket pour demander une donnée.
2.  Le Fils, en attente de lecture sur le socket, reçoit la requête.
3.  Le Fils génère un nombre aléatoire (via `random()`) normalisé entre 0 et 1.
4.  Le Fils écrit ce nombre (type `double`) sur le socket.
5.  Le Père lit le `double` et l'utilise pour ses coordonnées $(x, y)$.

Cette architecture découple la génération de données de leur traitement, simulant une architecture client-serveur locale bas niveau.

## 4. Compilation et Exécution

Le projet ne nécessite aucune bibliothèque externe hors de la bibliothèque standard C et des bibliothèques système POSIX.

### Compilation
```bash
gcc -o approximation Approximation.c