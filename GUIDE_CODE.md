# 📚 Guide Complet du Code - Système de Gestion de Bibliothèque

## 📖 Table des Matières

1. [Vue d'ensemble](#vue-densemble)
2. [Architecture du projet](#architecture-du-projet)
3. [Les fichiers de données](#les-fichiers-de-données)
4. [Les utilitaires](#les-utilitaires)
5. [La gestion de la bibliothèque](#la-gestion-de-la-bibliothèque)
6. [La gestion des emprunts](#la-gestion-des-emprunts)
7. [Les statistiques](#les-statistiques)
8. [Le programme principal](#le-programme-principal)
9. [Comment ça marche ensemble](#comment-ça-marche-ensemble)

---

## 🎯 Vue d'ensemble

Ce projet est une **application console en C** qui permet de gérer une bibliothèque : livres, emprunts, statistiques.

**Objectif** : Permettre à un bibliothécaire de gérer ses livres et les emprunts des adhérents.

**Technologies** : Langage C pur (C99), compilation avec GCC, pas de base de données (tout en mémoire).

---

## 🏗️ Architecture du Projet

Le projet est divisé en **6 modules** :

```
┌─────────────────────────────────────────────────────────┐
│                      main.c                             │
│              (Programme principal)                      │
└────────────┬─────────────────────┬──────────────────────┘
             │                     │
    ┌────────▼────────┐   ┌───────▼────────┐
    │  bibliotheque   │   │    emprunts    │
    │  (6 fonctions)  │   │  (7 fonctions) │
    └────────┬────────┘   └───────┬────────┘
             │                     │
    ┌────────▼────────┐   ┌───────▼────────┐
    │      stats      │   │      utils     │
    │  (5 fonctions)  │   │  (9 fonctions) │
    └────────┬────────┘   └───────┬────────┘
             │                     │
             └─────────┬───────────┘
                       ▼
                  ┌────────┐
                  │  data  │
                  │ (vars) │
                  └────────┘
```

**Principe** : Chaque module a un rôle précis et communique avec les autres via les fichiers `.h`.

---

## 📦 Les Fichiers de Données

### `data.h` et `data.c`

**Rôle** : Contenir toutes les données de l'application (livres et emprunts).

#### 📋 Structures de Données

**Pour les livres** (3 tableaux parallèles) :

```c
int T_NLivre[100];              // Les numéros des livres
char T_Titre[100][50];          // Les titres des livres
int T_Nbr_exemplaires[100];     // Combien d'exemplaires par livre
int nb_livres;                  // Combien de livres au total
```

**Exemple** :
```
Index:    0      1      2
NLivre:   101    102    103
Titre:    "Le Petit Prince"  "1984"  "Les Misérables"
Nb_ex:    5      4      3
```

**Pour les emprunts** (matrice 2D) :

```c
int T_Emprunts[500][8];   // 500 emprunts max, 8 colonnes
int nb_emprunts;          // Nombre d'emprunts actuels
```

**Structure d'un emprunt** :
```
[0]      [1]       [2] [3] [4]    [5] [6] [7]
CIN   N°Livre    J1  M1  A1     J2  M2  A2
12345   101      15  10  2024   15  11  2024
└─────┘ └─────┘  └─────────┘    └─────────┘
Adhérent Livre   Date emprunt   Date retour
```

#### 🔧 Fonctions

| Fonction | Rôle |
|---|---|
| `init_data()` | Charge 5 livres et 3 emprunts au démarrage |
| `initialiser_donnees()` | Appelle `init_data()` (wrapper) |

**Pourquoi 3 tableaux au lieu d'une structure ?**
> L'énoncé du projet impose cette méthode pour simplifier (pas de pointeurs, pas de malloc).

---

## 🛠️ Les Utilitaires

### `utils.h` et `utils.c`

**Rôle** : Fonctions génériques utilisées partout dans le projet.

#### 🎨 Interface Utilisateur

| Fonction | Ce qu'elle fait | Exemple |
|---|---|---|
| `clear_screen()` | Efface l'écran | `system("clear")` |
| `pause()` | Attend que l'utilisateur appuie sur Entrée | "Appuyez sur Entrée..." |
| `saisir_entier(msg)` | Demande un nombre et vérifie qu'il est valide | Redemande si erreur |

**Exemple d'utilisation** :
```c
int age = saisir_entier("Votre âge : ");
// Si l'utilisateur tape "abc" → erreur, redemande
// Si l'utilisateur tape "25" → retourne 25
```

#### 📅 Gestion des Dates

| Fonction | Ce qu'elle fait |
|---|---|
| `date_valide(j, m, a)` | Vérifie si 31/02/2024 est valide (non !) |
| `est_bissextile(annee)` | 2024 est bissextile ? → Oui |
| `jours_dans_mois(m, a)` | Février 2024 a combien de jours ? → 29 |
| `comparer_dates()` | 15/10/2024 < 20/10/2024 ? → Oui (-1) |
| `ajouter_mois()` | 31/01/2024 + 1 mois → 29/02/2024 |

**Exemple pratique** :
```c
int j = 31, m = 1, a = 2024;
ajouter_mois(&j, &m, &a);
// Résultat : j=29, m=2, a=2024 (pas 31/02 !)
```

#### 🔧 Utilitaires Buffer

| Fonction | Ce qu'elle fait |
|---|---|
| `vider_buffer()` | Vide le buffer clavier (évite bugs scanf) |

---

## 📚 La Gestion de la Bibliothèque

### `bibliotheque.h` et `bibliotheque.c`

**Rôle** : Tout ce qui concerne les livres (ajouter, supprimer, chercher...).

#### 🔍 Fonctions de Recherche

**`trouver_livre_par_numero(n_livre)`**

Cherche un livre par son numéro et retourne sa position.

```c
int index = trouver_livre_par_numero(101);
// Si trouvé → retourne 0, 1, 2...
// Si pas trouvé → retourne -1
```

**Comment ça marche** :
```c
for (int i = 0; i < nb_livres; i++) {
    if (T_NLivre[i] == 101) return i;  // Trouvé !
}
return -1;  // Pas trouvé
```

**`compter_exemplaires_empruntes(n_livre)`**

Compte combien d'exemplaires d'un livre sont empruntés.

```c
int empruntes = compter_exemplaires_empruntes(101);
// Parcourt tous les emprunts et compte ceux du livre 101
```

#### ➕ Ajouter un Livre

**`ajouter_livre()`**

1. Demande le numéro du livre
2. Vérifie qu'il n'existe pas déjà
3. Demande le titre
4. Demande le nombre d'exemplaires
5. Ajoute le livre aux tableaux

**Code simplifié** :
```c
int n_livre = saisir_entier("Numéro : ");
if (trouver_livre_par_numero(n_livre) != -1) {
    printf("❌ Déjà existant");
    return;
}
fgets(T_Titre[nb_livres], 50, stdin);  // Lire le titre
T_NLivre[nb_livres] = n_livre;
nb_livres++;  // Un livre de plus !
```

#### 🗑️ Supprimer un Livre

**`supprimer_livre()`**

1. Demande le numéro
2. Vérifie qu'il n'est PAS emprunté
3. Demande confirmation
4. Décale tous les livres suivants

**Exemple de décalage** :
```
Avant (supprimer index 1) :
[0] 101 "Livre A"
[1] 102 "Livre B"  ← À supprimer
[2] 103 "Livre C"
[3] 104 "Livre D"

Après (décalage) :
[0] 101 "Livre A"
[1] 103 "Livre C"  ← Décalé
[2] 104 "Livre D"  ← Décalé
nb_livres = 3
```

#### ✏️ Modifier Exemplaires

**`modifier_exemplaires()`**

Important : **Ne peut pas descendre sous le nombre d'emprunts !**

```
Livre 101 : 10 exemplaires
Empruntés : 7
Disponibles : 3

Si vous mettez 5 → ❌ ERREUR (7 sont empruntés !)
Si vous mettez 12 → ✅ OK
```

#### 🔍 Rechercher un Livre

**`rechercher_livre()`**

Deux modes :
1. **Par numéro** : exact (101)
2. **Par titre** : partiel ("Harry" trouve "Harry Potter")

```c
if (strstr(T_Titre[i], "Harry") != NULL) {
    // Trouvé !
}
```

#### 📗 Livres Disponibles

**`afficher_livres_disponibles()`**

Affiche seulement les livres avec au moins 1 exemplaire dispo.

```c
int dispo = T_Nbr_exemplaires[i] - compter_exemplaires_empruntes(n);
if (dispo > 0) {
    // Afficher ce livre
}
```

---

## 📖 La Gestion des Emprunts

### `emprunts.h` et `emprunts.c`

**Rôle** : Gérer les prêts de livres aux adhérents.

#### 🔢 Fonctions de Comptage

**`compter_emprunts_adherent(cin)`**

Compte combien de livres un adhérent a empruntés.

```c
int compte = 0;
for (int i = 0; i < nb_emprunts; i++) {
    if (T_Emprunts[i][0] == 12345) {  // CIN
        compte++;
    }
}
// Max autorisé = 7
```

**`livre_disponible(n_livre)`**

Vérifie si on peut emprunter un livre.

```c
int total = T_Nbr_exemplaires[index];
int empruntes = compter_exemplaires_empruntes(n_livre);
return (total - empruntes) > 0;  // Au moins 1 dispo ?
```

#### ➕ Ajouter un Emprunt

**`ajouter_emprunt()`**

**Étapes** :
1. Demander le CIN
2. **Vérifier** : max 7 livres ?
3. Demander le numéro du livre
4. **Vérifier** : livre existe ?
5. **Vérifier** : livre disponible ?
6. Demander la date d'emprunt
7. **Calculer** : date retour = date emprunt + 1 mois
8. Enregistrer dans `T_Emprunts`

**Contraintes respectées** :
- ✅ Maximum 7 livres par adhérent
- ✅ Période de 1 mois
- ✅ Affiche la date de retour si indisponible

**Code simplifié** :
```c
if (compter_emprunts_adherent(cin) >= 7) {
    printf("❌ Maximum 7 livres");
    return;
}

if (!livre_disponible(n_livre)) {
    trouver_date_retour_proche(n_livre, &j, &m, &a);
    printf("📅 Disponible le %02d/%02d/%d", j, m, a);
    return;
}

// Calculer date retour
int j2 = j1, m2 = m1, a2 = a1;
ajouter_mois(&j2, &m2, &a2);  // +1 mois

// Enregistrer
T_Emprunts[nb_emprunts][0] = cin;
T_Emprunts[nb_emprunts][1] = n_livre;
T_Emprunts[nb_emprunts][2] = j1;
// ... etc
nb_emprunts++;
```

#### 📥 Enregistrer un Retour

**`enregistrer_retour()`**

1. Demande CIN + numéro livre
2. Cherche l'emprunt correspondant
3. **Supprime** l'emprunt (décalage)

```c
// Trouver l'emprunt
for (int i = 0; i < nb_emprunts; i++) {
    if (T_Emprunts[i][0] == cin && T_Emprunts[i][1] == n_livre) {
        index = i;
        break;
    }
}

// Décaler tous les emprunts suivants
for (int i = index; i < nb_emprunts - 1; i++) {
    for (int j = 0; j < 8; j++) {
        T_Emprunts[i][j] = T_Emprunts[i + 1][j];
    }
}
nb_emprunts--;
```

#### ⚠️ Livres en Retard

**`afficher_livres_en_retard()`**

1. Demande une date de référence (ex: aujourd'hui)
2. Compare avec les dates de retour prévues
3. Affiche ceux dont la date de retour est passée

```c
if (comparer_dates(date_retour, date_reference) < 0) {
    // Ce livre est en retard !
}
```

**Exemple** :
```
Date référence : 15/11/2024
Emprunt 1 : retour prévu 10/11/2024 → EN RETARD (10 < 15)
Emprunt 2 : retour prévu 20/11/2024 → OK (20 > 15)
```

#### 📅 Emprunts par Date

**`afficher_emprunts_date()`**

Affiche tous les emprunts qui doivent être rendus un jour précis.

```c
if (T_Emprunts[i][5] == jour && 
    T_Emprunts[i][6] == mois && 
    T_Emprunts[i][7] == annee) {
    // Cet emprunt doit être rendu ce jour !
}
```

#### 🗑️ Supprimer par Période

**`supprimer_emprunts_periode()`**

1. Demande une période (date début → date fin)
2. **Affiche** tous les emprunts concernés
3. Demande **confirmation**
4. Supprime tous les emprunts dans cette période

**Exemple** :
```
Période : 01/10/2024 → 31/10/2024

Emprunts trouvés :
- CIN 12345, Livre 101, emprunté le 15/10/2024
- CIN 67890, Livre 102, emprunté le 20/10/2024

Supprimer ? (o/n) : o
✅ 2 emprunts supprimés
```

---

## 📊 Les Statistiques

### `stats.h` et `stats.c`

**Rôle** : Analyser les données pour donner des informations utiles.

#### 📈 Statistiques Générales

**`afficher_stats_generales()`**

Compte :
- Le nombre de livres
- Le nombre d'adhérents **uniques**
- Le nombre d'emprunts

**Comment compter les adhérents uniques** :
```c
int adherents[500];
int nb_adherents = 0;

for (chaque emprunt) {
    int cin = T_Emprunts[i][0];
    
    // Ce CIN existe déjà ?
    int existe = 0;
    for (int j = 0; j < nb_adherents; j++) {
        if (adherents[j] == cin) {
            existe = 1;
            break;
        }
    }
    
    // Nouveau CIN → ajouter
    if (!existe) {
        adherents[nb_adherents++] = cin;
    }
}
```

#### 🏆 Livres Plus Empruntés

**`livres_plus_empruntes()`**

1. Compte combien de fois chaque livre a été emprunté
2. Trouve le maximum
3. Affiche tous les livres avec ce maximum

**Exemple** :
```c
int compteurs[100] = {0};  // Un compteur par livre

// Compter
for (int i = 0; i < nb_emprunts; i++) {
    int n_livre = T_Emprunts[i][1];
    int index = trouver_livre_par_numero(n_livre);
    compteurs[index]++;
}

// Trouver le max
int max = 0;
for (int i = 0; i < nb_livres; i++) {
    if (compteurs[i] > max) max = compteurs[i];
}

// Afficher ceux qui ont le max
for (int i = 0; i < nb_livres; i++) {
    if (compteurs[i] == max) {
        printf("%s : %d emprunts\n", T_Titre[i], max);
    }
}
```

**Résultat possible** :
```
🏆 Maximum d'emprunts : 5

Le Petit Prince : 5 emprunts
1984 : 5 emprunts
```

#### 📕 Livres Jamais Empruntés

**`livres_jamais_empruntes()`**

Pour chaque livre, vérifie s'il apparaît dans les emprunts.

```c
for (int i = 0; i < nb_livres; i++) {
    int emprunte = 0;
    
    // Chercher ce livre dans les emprunts
    for (int j = 0; j < nb_emprunts; j++) {
        if (T_Emprunts[j][1] == T_NLivre[i]) {
            emprunte = 1;  // Trouvé !
            break;
        }
    }
    
    if (!emprunte) {
        printf("%s n'a jamais été emprunté\n", T_Titre[i]);
    }
}
```

#### 📅 Plus Empruntés sur Période

**`livres_plus_empruntes_periode()`**

Même principe que "plus empruntés", mais seulement pour une période donnée.

```c
for (int i = 0; i < nb_emprunts; i++) {
    int j = T_Emprunts[i][2];
    int m = T_Emprunts[i][3];
    int a = T_Emprunts[i][4];
    
    // Dans la période ?
    if (comparer_dates(j, m, a, debut) >= 0 &&
        comparer_dates(j, m, a, fin) <= 0) {
        // Compter cet emprunt
        compteurs[index]++;
    }
}
```

#### 👥 Adhérents Plus Fréquents

**`adherents_plus_frequents()`**

1. Compte les emprunts par adhérent
2. Trouve le maximum
3. Affiche les adhérents avec ce max

**Structure utilisée** :
```c
typedef struct {
    int cin;      // Le CIN de l'adhérent
    int count;    // Nombre d'emprunts
} AdherentStat;

AdherentStat stats[500];
```

**Exemple de résultat** :
```
🏆 Maximum d'emprunts : 3

CIN 12345 : 3 emprunts
CIN 67890 : 3 emprunts
```

---

## 🚀 Le Programme Principal

### `main.c`

**Rôle** : Point d'entrée, affiche le menu principal et appelle les sous-menus.

#### 🎯 Fonction `main()`

**Déroulement** :

```c
int main() {
    // 1. Charger les données
    initialiser_donnees();
    
    // 2. Message de bienvenue
    printf("✅ Données chargées !\n");
    printf("   📚 %d livres\n", nb_livres);
    printf("   📖 %d emprunts\n", nb_emprunts);
    
    // 3. Boucle du menu principal
    do {
        afficher_menu_principal();
        choix = saisir_entier("Votre choix : ");
        
        switch(choix) {
            case 1: menu_bibliotheque(); break;
            case 2: menu_emprunts(); break;
            case 3: menu_statistiques(); break;
            case 0: printf("Au revoir !"); break;
        }
    } while(choix != 0);
    
    return 0;
}
```

**Menu principal** :
```
╔═══════════════════════════════════════╗
║  SYSTÈME DE GESTION DE BIBLIOTHÈQUE  ║
╚═══════════════════════════════════════╝

1. Gestion de la bibliothèque
2. Gestion des emprunts
3. Statistiques
0. Quitter
```

#### 🔄 Flux de Navigation

```
main()
  │
  ├─> 1. menu_bibliotheque()
  │     ├─> 1. Afficher livres
  │     ├─> 2. Ajouter livre
  │     ├─> 3. Supprimer livre
  │     └─> ... retour menu principal
  │
  ├─> 2. menu_emprunts()
  │     ├─> 1. Ajouter emprunt
  │     ├─> 2. Consulter adhérent
  │     └─> ... retour menu principal
  │
  └─> 3. menu_statistiques()
        ├─> 1. Stats générales
        ├─> 2. Plus empruntés
        └─> ... retour menu principal
```

---

## 🔗 Comment Ça Marche Ensemble

### 🎬 Scénario Complet : Emprunter un Livre

Imaginons qu'un adhérent (CIN 99999) veut emprunter le livre 103.

**1. Menu principal → choix 2** (Emprunts)

```c
main() appelle menu_emprunts()
```

**2. Menu emprunts → choix 1** (Ajouter)

```c
menu_emprunts() appelle ajouter_emprunt()
```

**3. Dans `ajouter_emprunt()`**

```c
// Demander le CIN
int cin = saisir_entier("CIN : ");  // utils.c
// → 99999

// Vérifier la limite
if (compter_emprunts_adherent(99999) >= 7) {  // emprunts.c
    // STOP si ≥ 7
}

// Demander le livre
int n_livre = saisir_entier("Livre : ");  // utils.c
// → 103

// Vérifier que le livre existe
if (trouver_livre_par_numero(103) == -1) {  // bibliotheque.c
    // STOP si inexistant
}

// Vérifier disponibilité
if (!livre_disponible(103)) {  // emprunts.c
    // Cette fonction appelle :
    //   - trouver_livre_par_numero(103)  // bibliotheque.c
    //   - compter_exemplaires_empruntes(103)  // bibliotheque.c
    
    // Si indisponible, afficher date retour proche
    trouver_date_retour_proche(103, &j, &m, &a);  // emprunts.c
    printf("Disponible le %02d/%02d/%d", j, m, a);
    // STOP
}

// Demander la date d'emprunt
printf("Date : ");
j1 = saisir_entier("Jour : ");  // utils.c
// ...

// Vérifier que la date est valide
if (!date_valide(j1, m1, a1)) {  // utils.c
    // Redemander
}

// Calculer la date de retour (+1 mois)
int j2 = j1, m2 = m1, a2 = a1;
ajouter_mois(&j2, &m2, &a2);  // utils.c

// Enregistrer dans T_Emprunts (data.c)
T_Emprunts[nb_emprunts][0] = 99999;  // CIN
T_Emprunts[nb_emprunts][1] = 103;    // Livre
T_Emprunts[nb_emprunts][2] = j1;     // Jour emprunt
// ...
nb_emprunts++;

printf("✅ Emprunt enregistré !");
pause();  // utils.c
```

**4. Retour au menu emprunts**

```c
do { ... } while(choix != 0);
```

**5. Choix 0 → Retour menu principal**

```c
return;
```

**6. Menu principal → choix 0 → Quitter**

```c
return 0;  // Fin du programme
```

---

### 🔄 Dépendances Entre Modules

```
main.c
  ├─ Utilise → bibliotheque.c (menu_bibliotheque)
  ├─ Utilise → emprunts.c (menu_emprunts)
  ├─ Utilise → stats.c (menu_statistiques)
  └─ Utilise → utils.c (clear_screen, pause, saisir_entier)

bibliotheque.c
  ├─ Utilise → data.c (T_NLivre, T_Titre, nb_livres)
  └─ Utilise → utils.c (saisir_entier, pause, clear_screen)

emprunts.c
  ├─ Utilise → data.c (T_Emprunts, nb_emprunts)
  ├─ Utilise → bibliotheque.c (trouver_livre_par_numero, compter_exemplaires_empruntes)
  └─ Utilise → utils.c (toutes les fonctions dates + saisie)

stats.c
  ├─ Utilise → data.c (tous les tableaux)
  ├─ Utilise → bibliotheque.c (trouver_livre_par_numero)
  └─ Utilise → utils.c (dates, affichage)

utils.c
  └─ Pas de dépendances (module indépendant)

data.c
  └─ Pas de dépendances (juste les données)
```

---

## 📚 Résumé par Module

| Module | Rôle | Fonctions Clés | Dépend de |
|---|---|---|---|
| **data** | Stocker les données | `init_data()` | Rien |
| **utils** | Outils génériques | `saisir_entier()`, `date_valide()`, `ajouter_mois()` | Rien |
| **bibliotheque** | Gérer les livres | `ajouter_livre()`, `supprimer_livre()`, `rechercher_livre()` | data, utils |
| **emprunts** | Gérer les prêts | `ajouter_emprunt()`, `enregistrer_retour()` | data, utils, bibliotheque |
| **stats** | Analyser | `livres_plus_empruntes()`, `adherents_plus_frequents()` | data, utils, bibliotheque |
| **main** | Point d'entrée | `main()`, `afficher_menu_principal()` | Tous les autres |

---

## 🎓 Concepts Importants

### 1. Tableaux Parallèles

Au lieu de :
```c
struct Livre {
    int numero;
    char titre[50];
    int nb_ex;
};
struct Livre livres[100];
```

On utilise :
```c
int T_NLivre[100];
char T_Titre[100][50];
int T_Nbr_exemplaires[100];
```

**Avantage** : Simple, pas de pointeurs.  
**Inconvénient** : Faut gérer 3 tableaux en parallèle.

### 2. Suppression par Décalage

Pour supprimer un élément d'un tableau, on décale tous les suivants :

```c
// Supprimer l'index 2
[0] [1] [2] [3] [4]
 A   B   C   D   E

// Décaler
for (i = 2; i < nb-1; i++) {
    tableau[i] = tableau[i+1];
}

// Résultat
[0] [1] [2] [3]
 A   B   D   E
```

### 3. Recherche Linéaire

Pour trouver un élément, on parcourt tout le tableau :

```c
for (int i = 0; i < nb_elements; i++) {
    if (tableau[i] == valeur_cherchee) {
        return i;  // Trouvé à l'index i
    }
}
return -1;  // Pas trouvé
```

**Complexité** : O(n) – Pas optimal mais simple.

### 4. Validation des Saisies

Toujours vérifier les entrées utilisateur :

```c
do {
    scanf("%d", &valeur);
    if (valeur < 0) {
        printf("❌ Doit être positif");
    }
} while (valeur < 0);
```

---

## 💡 Points Clés à Retenir

1. **Modularité** : Chaque fichier a un rôle précis
2. **Réutilisabilité** : Les fonctions utils sont utilisées partout
3. **Validation** : Toutes les saisies sont vérifiées
4. **Clarté** : Messages clairs pour guider l'utilisateur
5. **Simplicité** : Pas de structures complexes, juste des tableaux

---

## 🐛 Pièges à Éviter

### Problème 1 : Buffer scanf

```c
scanf("%d", &n);
fgets(titre, 50, stdin);  // ❌ Ne marche pas !
```

**Solution** :
```c
scanf("%d", &n);
vider_buffer();  // ✅ Vider le \n restant
fgets(titre, 50, stdin);
```

### Problème 2 : Suppression sans vérification

```c
// ❌ Supprimer un livre emprunté
supprimer_livre(101);
// → Les emprunts pointent vers un livre inexistant !
```

**Solution** :
```c
if (compter_exemplaires_empruntes(101) > 0) {
    printf("❌ Impossible, livre emprunté");
    return;
}
```

### Problème 3 : Dates invalides

```c
// ❌ 31 février n'existe pas !
```

**Solution** :
```c
if (!date_valide(31, 2, 2024)) {
    printf("❌ Date invalide");
}
```

---

## 🎯 Pour Aller Plus Loin

**Améliorations possibles** :
1. Sauvegarder dans un fichier (persistance)
2. Trier les livres par titre
3. Système de réservation
4. Gestion des amendes
5. Interface graphique (GTK)

---

## 📞 Support

Pour toute question sur le code :
1. Lire ce guide
2. Regarder les commentaires dans les `.c`
3. Tester avec `./test_simple` et `./test_ajout`

---

**Bonne chance ! 🚀**
