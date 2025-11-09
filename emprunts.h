#ifndef EMPRUNTS_H
#define EMPRUNTS_H

/**
 * Menu principal de gestion des emprunts
 */
void menu_emprunts();

/**
 * Ajoute un nouvel emprunt
 * Vérifie la disponibilité, la limite de 7 livres par adhérent
 */
void ajouter_emprunt();

/**
 * Consulte tous les emprunts d'un adhérent donné
 */
void consulter_emprunts_adherent();

/**
 * Enregistre le retour d'un livre emprunté
 */
void enregistrer_retour();

/**
 * Affiche tous les emprunts en cours
 */
void afficher_emprunts_en_cours();

/**
 * Affiche les livres en retard par rapport à une date donnée
 */
void afficher_livres_en_retard();

/**
 * Affiche les emprunts pour une date de retour prévue
 */
void afficher_emprunts_par_date();

/**
 * Supprime les emprunts dans une période donnée
 */
void supprimer_emprunts_periode();

/**
 * Compte le nombre d'emprunts actifs d'un adhérent
 * @param n_cin Numéro CIN de l'adhérent
 * @return Nombre d'emprunts actifs
 */
int compter_emprunts_adherent(int n_cin);

/**
 * Vérifie si un livre est disponible
 * @param n_livre Numéro du livre
 * @return 1 si disponible, 0 sinon
 */
int livre_disponible(int n_livre);

/**
 * Trouve la date de retour la plus proche pour un livre
 * @param n_livre Numéro du livre
 * @param j Pointeur vers le jour
 * @param m Pointeur vers le mois
 * @param a Pointeur vers l'année
 * @return 1 si trouvé, 0 sinon
 */
int date_retour_proche(int n_livre, int *j, int *m, int *a);

#endif