# Gestionnaire de Contacts (C++ Console)

Ce projet est une application console en C++ permettant de gérer facilement une liste de contacts.

## Fonctionnalités

- Ajouter un contact (Nom, Prénom, Téléphone, Email)
- Afficher tous les contacts (tableau coloré et aligné)
- Rechercher un contact par nom ou prénom (insensible à la casse)
- Modifier un contact (possibilité de conserver les valeurs)
- Supprimer un contact (avec confirmation)
- Sauvegarder les contacts dans un fichier CSV
- Charger les contacts depuis le fichier CSV au démarrage
- Interface colorée et conviviale

## Utilisation

### Compilation

Dans le terminal, placez-vous dans le dossier du projet et tapez :

```sh
g++ main.cpp -o contact
```

### Exécution

Lancez le programme :

```sh
./contact
```

### Menu principal

Suivez les instructions à l'écran pour gérer vos contacts.

## Exemples d'utilisation

### Ajouter un contact

```
Nom : Dupont
Prénom : Alice
Téléphone : 0601020304
Email : alice.dupont@email.com
Contact ajouté avec succès !
```

### Afficher tous les contacts

```
Liste des contacts :
--------------------------------------------------------------------------------
| # | Nom                | Prénom             | Téléphone        | Email         |
--------------------------------------------------------------------------------
|  1 | Dupont             | Alice              | 0601020304       | alice.dupont@email.com |
|  2 | Martin             | Bob                | 0604050607       | bob.martin@email.com   |
--------------------------------------------------------------------------------
```

### Rechercher un contact

```
Entrez le nom ou le prénom à rechercher : Alice
1. Dupont Alice | Tel: 0601020304 | Email: alice.dupont@email.com
```

### Modifier un contact

```
Entrez le numéro du contact à modifier : 1
Nouveau nom (actuel: Dupont) : Dupont
Nouveau prénom (actuel: Alice) : Alicia
Nouveau téléphone (actuel: 0601020304) : 0600000000
Nouvel email (actuel: alice.dupont@email.com) :
Contact modifié avec succès !
```

### Supprimer un contact

```
Entrez le numéro du contact à supprimer : 2
Êtes-vous sûr de vouloir supprimer ce contact ? (o/n) : o
Contact supprimé avec succès !
```

## Format du fichier CSV

Le fichier `contacts.csv` est généré automatiquement. Chaque ligne correspond à un contact :

```
Nom,Prénom,Téléphone,Email
```

## Personnalisation

- Les couleurs sont compatibles avec la plupart des terminaux macOS/Linux.