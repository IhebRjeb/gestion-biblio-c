#ifndef DATA_H
#define DATA_H

#define MAX_LIVRES 100
#define MAX_EMPRUNTS 500
#define MAX_TITRE 50

// Tableaux pour les livres
extern int T_NLivre[MAX_LIVRES];
extern char T_Titre[MAX_LIVRES][MAX_TITRE];
extern int T_Nbr_exemplaires[MAX_LIVRES];
extern int nb_livres;

// Matrice des emprunts: [N_CIN, N_Livre, J1, M1, A1, J2, M2, A2]
extern int T_Emprunts[MAX_EMPRUNTS][8];
extern int nb_emprunts;

// Fonctions d'initialisation
void init_data();
void initialiser_donnees();

#endif