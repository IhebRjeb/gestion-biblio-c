#ifndef UTILS_H
#define UTILS_H

/**
 * Efface l'écran de la console
 */
void clear_screen();

/**
 * Met en pause et attend une entrée utilisateur
 */
void pause();

/**
 * Saisie sécurisée d'un entier avec message
 * @param message Message à afficher
 * @return Entier saisi
 */
int saisir_entier(const char *message);

/**
 * Vide le buffer d'entrée
 */
void vider_buffer();

/**
 * Vérifie si une date est valide
 * @param jour Jour (1-31)
 * @param mois Mois (1-12)
 * @param annee Année
 * @return 1 si valide, 0 sinon
 */
int date_valide(int jour, int mois, int annee);

/**
 * Compare deux dates
 * @return -1 si date1 < date2, 0 si égales, 1 si date1 > date2
 */
int comparer_dates(int j1, int m1, int a1, int j2, int m2, int a2);

/**
 * Ajoute un mois à une date
 * @param j Pointeur vers le jour
 * @param m Pointeur vers le mois
 * @param a Pointeur vers l'année
 */
void ajouter_mois(int *j, int *m, int *a);

/**
 * Affiche une date au format JJ/MM/AAAA
 */
void afficher_date(int jour, int mois, int annee);

/**
 * Calcule le nombre de jours dans un mois
 */
int jours_dans_mois(int mois, int annee);

/**
 * Vérifie si une année est bissextile
 */
int est_bissextile(int annee);

#endif