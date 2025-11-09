#ifndef BIBLIOTHEQUE_H
#define BIBLIOTHEQUE_H

/**
 * Menu principal de gestion de la bibliothèque
 */
void menu_bibliotheque();

/**
 * Affiche tous les livres de la bibliothèque
 */
void afficher_tous_livres();

/**
 * Ajoute un nouveau livre à la bibliothèque
 */
void ajouter_livre();

/**
 * Supprime un livre s'il n'est pas emprunté
 */
void supprimer_livre();

/**
 * Modifie le nombre d'exemplaires d'un livre
 */
void modifier_exemplaires();

/**
 * Recherche un livre par titre ou numéro
 */
void rechercher_livre();

/**
 * Affiche les livres disponibles avec leur nombre d'exemplaires
 */
void afficher_livres_disponibles();

/**
 * Trouve l'index d'un livre par son numéro
 * @param n_livre Numéro du livre
 * @return Index dans le tableau, ou -1 si non trouvé
 */
int trouver_livre_par_numero(int n_livre);

/**
 * Compte le nombre d'exemplaires empruntés d'un livre
 * @param n_livre Numéro du livre
 * @return Nombre d'exemplaires actuellement empruntés
 */
int compter_exemplaires_empruntes(int n_livre);

#endif