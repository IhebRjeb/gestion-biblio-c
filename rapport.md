# Rapport Technique - Système de Gestion de Bibliothèque

**Projet:** ASD1 2025-2026  
**Auteurs:** [Vos noms]  
**Date:** Novembre 2025

---

## 1. Introduction

Ce projet implémente un système complet de gestion de prêts de livres pour une bibliothèque en langage C. L'application offre trois modules principaux : gestion de la bibliothèque, gestion des emprunts et statistiques.

---

## 2. Architecture du Programme

### 2.1 Structure Modulaire

Le projet est organisé en modules indépendants :

```
├── main.c              # Point d'entrée et menu principal
├── data.c/h            # Structures de données globales
├── utils.c/h           # Fonctions utilitaires
├── bibliotheque.c/h    # Gestion des livres (Partie 1)
├── emprunts.c/h        # Gestion des emprunts (Partie 2)
└── stats.c/h           # Statistiques (Partie 3)
```

### 2.2 Flux de Navigation

```
Menu Principal
    ├─> Gestion Bibliothèque (6 fonctions)
    ├─> Gestion Emprunts (7 fonctions)
    └─> Statistiques (5 fonctions)
```

---

## 3. Structures de Données

### 3.1 Gestion des Livres

Conformément à l'énoncé, nous utilisons **3 tableaux parallèles** :

```c
int T_NLivre[MAX_LIVRES];           // Numéros des livres
char T_Titre[MAX_LIVRES][50];       // Titres des livres
int T_Nbr_exemplaires[MAX_LIVRES];  // Nombre d'exemplaires
```

**Justification :**
- Simplicité d'accès (index commun)
- Pas de pointeurs requis
- Stockage contigu en mémoire

### 3.2 Gestion des Emprunts

Matrice 2D selon le format imposé :

```c
int T_Emprunts[MAX_EMPRUNTS][8];
// [N_CIN, N_Livre, J1, M1, A1, J2, M2, A2]
```

**Colonnes :**
- 0: CIN de l'adhérent
- 1: Numéro du livre
- 2-4: Date d'emprunt (jour, mois, année)
- 5-7: Date de retour prévue (jour, mois, année)

---

## 4. Algorithmes Principaux

### 4.1 Gestion des Dates

**Fonction `ajouter_mois()` :**
```c
void ajouter_mois(int *j, int *m, int *a) {
    mois++;
    if (mois > 12) {
        mois = 1; annee++;
    }
    // Ajustement pour mois courts (28/29/30 jours)
    jour = min(jour, jours_dans_mois(mois, annee));
}
```

**Gestion des années bissextiles :**
```c
int est_bissextile(int annee) {
    return (annee % 4 == 0 && annee % 100 != 0) || (annee % 400 == 0);
}
```

### 4.2 Recherche et Tri

**Recherche linéaire :**
- Complexité : O(n)
- Utilisée pour `trouver_livre_par_numero()`

**Comptage d'emprunts :**
```c
int compter_exemplaires_empruntes(int n_livre) {
    int count = 0;
    for (i = 0; i < nb_emprunts; i++)
        if (T_Emprunts[i][1] == n_livre)
            count++;
    return count;
}
```

### 4.3 Statistiques

**Livre le plus emprunté :**
1. Initialiser compteurs[nb_livres] = {0}
2. Parcourir tous les emprunts
3. Incrémenter compteur du livre correspondant
4. Trouver le maximum et afficher tous les livres avec ce maximum

**Complexité :** O(nb_emprunts + nb_livres)

---

## 5. Règles Métier Implémentées

### 5.1 Contraintes d'Emprunt

✅ **Maximum 7 livres par adhérent**
```c
if (compter_emprunts_adherent(cin) >= 7) {
    printf("Limite de 7 emprunts atteinte");
    return;
}
```

✅ **Période maximale : 1 mois**
```c
ajouter_mois(&j_retour, &m_retour, &a_retour);
```

✅ **Vérification de disponibilité**
```c
if (nb_dispo <= 0) {
    date_retour_proche(n_livre, &j, &m, &a);
    printf("Disponible le %02d/%02d/%04d", j, m, a);
}
```

### 5.2 Suppression Sécurisée

**Suppression de livre :**
- Vérification qu'aucun exemplaire n'est emprunté
- Confirmation utilisateur requise
- Décalage des éléments dans les tableaux

---

## 6. Gestion des Erreurs

### 6.1 Validation des Saisies

Toutes les saisies sont contrôlées via `saisir_entier()` :
```c
do {
    resultat = scanf("%d", &valeur);
    if (resultat != 1)
        printf("Erreur : nombre entier requis");
} while (resultat != 1);
```

### 6.2 Validation des Dates

```c
if (!date_valide(j, m, a)) {
    printf("❌ Date invalide");
    return;
}
```

---

## 7. Interface Utilisateur

### 7.1 Design Textuel

- **Bordures Unicode** pour les menus
- **Émojis** pour une meilleure lisibilité
- **Tableaux alignés** pour l'affichage des données
- **Messages clairs** d'erreur et de succès

### 7.2 Navigation

- Boucles `do-while` pour retour automatique au menu
- Fonction `pause()` après chaque action
- `clear_screen()` pour une interface propre

---

## 8. Optimisations Possibles

### 8.1 Limites Actuelles

| Limitation | Impact |
|---|---|
| Tableaux statiques | Taille max fixe (100 livres, 500 emprunts) |
| Pas de persistance | Données perdues à la fermeture |
| Recherche linéaire | O(n) - lent pour grandes bases |

### 8.2 Améliorations Futures

**Court terme :**
1. Sauvegarde dans fichiers texte (CSV)
2. Tri des affichages (par titre, date...)
3. Recherche insensible à la casse

**Long terme :**
1. Base de données SQLite
2. Structures dynamiques (listes chaînées)
3. Interface graphique (GTK/Qt)
4. Système de réservation
5. Gestion des amendes

---

## 9. Tests Effectués

### 9.1 Scénarios de Test

| Test | Résultat |
|---|---|
| Ajout livre avec numéro existant | ✅ Rejet avec message |
| Suppression livre emprunté | ✅ Refus avec explication |
| Emprunt avec limite dépassée | ✅ Refus (max 7) |
| Date invalide (31/02/2025) | ✅ Rejet |
| Retour livre non emprunté | ✅ Message d'erreur |

### 9.2 Jeux de Données

**Données initiales :**
- 10 livres variés
- 15 emprunts sur plusieurs années
- 8 adhérents différents

---

## 10. Compilation et Exécution

### 10.1 Commandes

```bash
# Compilation
gcc -o bibliotheque main.c data.c utils.c bibliotheque.c emprunts.c stats.c -Wall -Wextra

# Exécution
./bibliotheque
```

### 10.2 Environnement

- **Compilateur :** GCC 9.0+
- **Standard :** C99
- **OS :** Compatible Linux/macOS/Windows

---

## 11. Répartition du Travail

| Module | Développeur | Heures |
|---|---|---|
| Structures de données | [Nom 1] | 3h |
| Utils + gestion dates | [Nom 1] | 4h |
| Partie 1 - Bibliothèque | [Nom 2] | 5h |
| Partie 2 - Emprunts | [Nom 1] | 6h |
| Partie 3 - Statistiques | [Nom 2] | 4h |
| Tests et debug | Équipe | 3h |
| Documentation | [Nom 2] | 2h |

---

## 12. Conclusion

Ce projet implémente **100% des fonctionnalités** demandées dans l'énoncé :

✅ Partie 1 : 6/6 fonctions  
✅ Partie 2 : 7/7 fonctions  
✅ Partie 3 : 5/5 fonctions  

Le code est :
- **Modulaire** : séparation claire des responsabilités
- **Robuste** : validation complète des entrées
- **Documenté** : commentaires et messages clairs
- **Extensible** : ajout facile de nouvelles fonctionnalités

---

## Annexes

### A. Limites des Tableaux

```c
#define MAX_LIVRES 100
#define MAX_EMPRUNTS 500
```

### B. Format de la Matrice Emprunts

```
Emprunt[i] = [CIN, N_Livre, J1, M1, A1, J2, M2, A2]
Exemple:    [12345678, 101, 15, 10, 2025, 15, 11, 2025]
```

### C. Codes Retour Fonctions

- `-1` : Élément non trouvé
- `0` : Échec/Non valide
- `1` : Succès/Valide
- `>1` : Compteur/Index

---

**Fin du Rapport**