# 🧪 Guide de Test - Application Bibliothèque

## ✅ Test 1: Affichage des livres initiaux

```bash
./bibliotheque
```

**Actions:**
1. Appuyer sur ENTRÉE (bienvenue)
2. Taper `1` (Gestion bibliothèque)
3. Taper `1` (Afficher tous les livres)

**Résultat attendu:**
```
5 livres affichés:
- 101: Le Petit Prince (5 ex.)
- 102: Les Misérables (3 ex.)
- 103: 1984 (4 ex.)
- 104: L'Étranger (2 ex.)
- 105: Le Seigneur des Anneaux (6 ex.)
```

---

## ✅ Test 2: Ajout d'un nouveau livre

**Actions:**
1. Menu principal → `1` (Gestion bibliothèque)
2. Taper `2` (Ajouter un livre)
3. Numéro: `106`
4. Titre: `Harry Potter`
5. Exemplaires: `5`

**Résultat attendu:**
```
✅ Livre ajouté avec succès !
```

---

## ✅ Test 3: Vérification après ajout

**Actions:**
1. Taper `1` (Afficher tous les livres)

**Résultat attendu:**
```
6 livres affichés:
- 101: Le Petit Prince (5 ex.)
- 102: Les Misérables (3 ex.)
- 103: 1984 (4 ex.)
- 104: L'Étranger (2 ex.)
- 105: Le Seigneur des Anneaux (6 ex.)
- 106: Harry Potter (5 ex.) ✅ NOUVEAU
```

---

## ✅ Test 4: Recherche de livre

**Actions:**
1. Taper `5` (Rechercher un livre)
2. Taper `2` (Par titre)
3. Titre: `Harry`

**Résultat attendu:**
```
✅ Résultats:
- 106: Harry Potter (5 ex.)
```

---

## ✅ Test 5: Livres disponibles

**Actions:**
1. Taper `6` (Livres disponibles)

**Résultat attendu:**
```
Tous les livres avec leurs exemplaires disponibles
(total - empruntés)
```

---

## 🐛 Si le titre est vide

**Cause:** Le buffer stdin n'était pas correctement vidé après `scanf()`

**Solution appliquée dans bibliotheque.c:**
```c
// Après saisir_entier(), le buffer est déjà vidé
printf("📝 Titre du livre : ");
if (fgets(T_Titre[nb_livres], MAX_TITRE, stdin) == NULL) {
    printf("❌ Erreur de saisie.\n");
    return;
}
// Retirer le \n et vérifier que le titre n'est pas vide
```

---

## 📊 Tests Réussis

- [x] Compilation sans erreurs ni warnings
- [x] Affichage des livres initiaux (5 livres)
- [x] Ajout manuel de livre (test_simple.c)
- [x] Saisie interactive du titre (test_ajout.c)
- [ ] Test dans l'application complète (à faire manuellement)

---

## 🚀 Lancer l'application

```bash
cd /Users/admin/DevProjects/LibC-Project
./bibliotheque
```

**Note:** À chaque redémarrage, vous repartez avec les 5 livres initiaux
(pas de persistance des données)
