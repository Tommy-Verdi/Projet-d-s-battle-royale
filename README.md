# SD2025_Tommy-VerdiOravec_Pier-LinoRateau

Projet de Systemes Distribués - L3 info 2025

# TODO

- Connexion Client - Serveur central
- Connexion Serveur central - Serveur stats
- Threads

## Installation

- Exécutez `make` dans les dossiers respectifs du client et du serveur central.
- Exécutez `make clean` pour nettoyer les fichiers compilés.

## Documentation

Dans les dossiers respectifs du client et du serveur central:
- `doxygen Doxyfile` 
- `firefox ./doc/html/index.html` (le graphe de dépendances de chaque fichier est dans l'onglet 'files')

Dans le dossier du serveur stats:
- Générez la Javadoc depuis un IDE (IntelliJ ou NetBeans testés).
- `firefox ./target/reports/index.html`

**Note**: La documentation est déjà dans le dépôt Git, donc normalement il n'est pas nécessaire de la régénérer (sauf si la source est modifiée).

## Choix de conception
Un fork par client, pas plus de processus, une session client sur le serveur peut se transformer en partie, 4 sockets TCP supplémentaires sont alors ouvertes pour permettre aux autres joueurs de s'y connecter tout en gardant leur session active sur le serveur. La socket UDP MULTICAST y est également configurée et ouverte. 

Les parties en cours sont stockées dans une liste chainée pour facilité l'ajout et la suppression. Un nombre prédéfinit de chainons sont pré-alloué au lancement du serveur. Lorsqu'un client se connecte, il reçoit un chainon (choisi avec un tableau de booléen) qui constitue la partie qu'il peut ou non démarrer en tant que maitre du jeu. 

La liste chainée, ainsi que le nombre de partie en cours et le nombre de client en ligne est partagé avec les processus fils via la fonction mmap(), qui permet d'allouer un espace mémoire partagé entre le père et ses fils.

Le port utilisé par une partie (qui diffère du port de connexion au serveur) est définit au lancement du serveur et commence au numéro du port du serveur + 1, puis s'incrément à chaque partie.

Le déroulement d'une partie est très stricte, et toute requête qui ne suit pas la logique de la partie mettra fin à celle-ci.

Pour se connecter à une partie, le client reçoit la liste des partie en cours, puis choisis celle qu'il veut rejoindre. Si la partie possède moins de 4 joueurs alors il peut s'y connecter et arrivera dans la salle d'attente de la partie.

Pour créer une partie, le client doit simplement la nommer. Il sera ensuite ammener dans une salle d'attente spécial depuis laquelle il pourra démarrer la partie s'il y a suffisament de joueurs.

Un système de menu inspiré des classes de la POO a été mis en place pour avoir un système flexible : une structure menu possède un message à affiché, des fonctions qui lui sont propres, des textes sélectionnable qui sont liés aux fonctions.

La navigation dans les menus du client se fait avec les touches fléchées et la touche entrée grâce à la bibliothèque ncurses.

## Scénario d'utilisation
Le serveur est lancé sur le port 5555.
8 Personnes veulent jouer en même temps. Elles se connectent sur le serveur en entrant leur pseudo, l'adresse du serveur ainsi que son port.
Deux personnes doivent créer une partie pour que tout le monde puisse jouer en même temps. Les 6 autres personnes choisissent la partie qu'ils veulent rejoindre grâce à la liste qui s'affiche. 
Une fois que les parties sont remplis, chaque MJ peut démarrer.

Déroulement d'une partie : 
Les 4 joueurs sont affichés sur l'écran avec leurs pvs. Au centre, les pseudos des deux personnes choisis pour duel apparaissent. Ils doivent chacun leur tour lancer leurs dés, qui s'affichent alors en bas de l'écran sous forme d'ASCII art (ainsi que sous forme de nombre), ils n'ont ensuite qu'a appuyer sur n'importe quelle touche pour envoyer le résultat au serveur qui en calculera le score.
Une fois les jets de dés envoyés par les deux duellistes, le serveur envoi une mise à jour globale des pvs de chaques joueurs. La perte de pv est définit par la différence entre les 2 scores (seul celui qui à le score le plus bas en perd).
Le prochain duel est ensuite affiché à l'écran.
Si un joueur tombe à 0pv, alors il ne sera plus sélectionné pour les futurs duels.
Une fois qu'il ne reste plus qu'un seul joueur, le serveur envoi un message de fin de partie comprenant le pseudo du gagnant qui sera affiché à l'écran de chaque joueur.

La partie est alors détruite et le chainon retiré de la liste des parties en cours.
Les clients retournent sur leurs session, dans le menu principal.

# Répartition du travail
- Tommy-Verdi Oravec
Client
Liaison client-serveur principal
Déroulement d'une partie
- Pier-lino Rateau
Serveur stat
Liaison serveur stat - serveur principal
Gestion globale des stats 

# Librairies utilisées

- **ncurses**: (Client) Terminal UI
- **JDBC SQLite Driver**: (Serveur stats) Utilisation d'une base de données SQLite avec Java

# Auteurs

Tommy-Verdi Oravec & Pier-lino Rateau

# License

GNU GPLv3
