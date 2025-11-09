# 📚 Système de Gestion de Bibliothèque

Application console complète en langage C pour gérer les livres et emprunts d'une bibliothèque.

## 🎯 Fonctionnalités

### 📚 Gestion de la Bibliothèque
- Afficher tous les livres
- Ajouter un nouveau livre
- Supprimer un livre (si non emprunté)
- Modifier le nombre d'exemplaires
- Rechercher un livre (par numéro ou titre)
- Afficher les livres disponibles

### 📖 Gestion des Emprunts
- Ajouter un emprunt (avec vérifications)
- Consulter les emprunts d'un adhérent
- Enregistrer un retour de livre
- Afficher tous les emprunts en cours
- Afficher les livres en retard
- Emprunts prévus pour une date précise
- Supprimer des emprunts par période

### 📊 Statistiques
- Statistiques générales (livres, adhérents, emprunts)
- Livres les plus empruntés
- Livres jamais empruntés
- Livres les plus empruntés sur une période
- Adhérents les plus fréquents

## 📁 Structure du Projet

```
bibliotheque/
├── main.c              # Programme principal et menu
├── data.c / data.h     # Structures de données globales
├── utils.c / utils.h   # Fonctions utilitaires
├── bibliotheque.c / bibliotheque.h  # Gestion des livres
├── emprunts.c / emprunts.h          # Gestion des emprunts
├── stats.c / stats.h                # Statistiques
├── README.md           # Ce fichier
└── rapport.md          # Rapport technique
```

## 🔧 Compilation

### Linux / macOS
```bash
gcc -o bibliotheque main.c data.c utils.c bibliotheque.c emprunts.c stats.c
```

### Windows (MinGW)
```bash
gcc -o bibliotheque.exe main.c data.c utils.c bibliotheque.c emprunts.c stats.c
```

### Alternative avec Makefile
Créer un fichier `Makefile`:
```makefile
CC = gcc
CFLAGS = -Wall -Wextra
SOURCES = main.c data.c utils.c bibliotheque.c emprunts.c stats.c
EXECUTABLE = bibliotheque

all:
	$(CC) $(CFLAGS) $(SOURCES) -o $(EXECUTABLE)

clean:
	rm -f $(EXECUTABLE)
```

Puis compiler avec:
```bash
make
```

## 🚀 Exécution

```bash
./bibliotheque
```

## 📋 Contraintes et Règles

- **Maximum 7 emprunts** par adhérent
- **Durée maximale d'emprunt**: 1 mois
- Les livres empruntés ne peuvent pas être supprimés
- Contrôle de disponibilité avant emprunt
- Validation des dates saisies
- Affichage de la date de retour la plus proche si livre indisponible

## 💾 Données Pré-chargées

Le système démarre avec:
- 5 livres exemples
- 3 emprunts en cours

Vous pouvez les modifier dans `data.c` (fonction `init_data()`)

## 🛠️ Technologies

- Langage: **C standard (C99)**
- Bibliothèques: `stdio.h`, `stdlib.h`, `string.h`
- Compilation: GCC compatible

## 📖 Utilisation

1. Lancez le programme
2. Naviguez avec les menus numérotés
3. Suivez les instructions à l'écran
4. Toutes les saisies sont contrôlées et validées

## ⚠️ Notes Importantes

- Toutes les dates doivent être valides
- Les numéros de livre doivent être uniques
- Le CIN identifie l'adhérent
- Les emprunts sont supprimés automatiquement lors du retour

## 👨‍💻 Auteur

Projet de gestion de bibliothèque - Développé en C

## 📄 Licence

Projet éducatif libre d'utilisation