# my_top

## Description

`my_top` est une ré-implémentation du célèbre outil `top`, permettant de surveiller les processus et l'utilisation système sur une machine Unix. Le programme utilise la bibliothèque `ncurses` pour l'affichage en terminal.

## Fonctionnalités

### Affichage des informations système
- Heure actuelle
- Durée de fonctionnement du système (uptime)
- Nombre d'utilisateurs connectés
- Load average
- Nombre de tâches (total, en cours, en veille, arrêtées, zombies)
- Utilisation CPU
- Mémoire et swap

### Affichage des informations pour chaque processus
- PID
- Nom de l’utilisateur
- Priorité (PR)
- Valeur nice (NI)
- Taille de la mémoire virtuelle (VIRT)
- Taille de la mémoire résidente (RES)
- Mémoire partagée (SHR)
- Statut du processus
- Pourcentage CPU et mémoire
- Temps écoulé depuis le démarrage
- Nom de la commande

### Options de lancement
- `-U <username>` : filtrer les processus par utilisateur
- `-d <seconds[.cents]>` : intervalle de rafraîchissement (par défaut : 3.0 secondes)
- `-n <frames>` : nombre de rafraîchissements avant arrêt (par défaut : illimité)

### Interactions clavier
- `E` : changer l’unité de mémoire des processus
- `Shift+E` : changer l’unité de mémoire du système
- Flèches haut/bas : défiler dans la liste des processus
- `K` : envoyer un signal à un processus (par défaut SIGTERM)

## Installation

Cloner le dépôt :
```
git clone <URL_DU_DEPOT>
cd G-PSU-100_my_top
```
Compiler avec Makefile :
```
make
```
Nettoyer les fichiers objets ou le binaire :
```
make clean
make fclean
```

###Usage

Lancer 'my_top' sans option :
```
./my_top
```

Lancer 'my_top' pour un utilisateur spécifique avec intervalle et nombre de frames :
```
./my_top -U clery -d 1.5 -n 10
```
