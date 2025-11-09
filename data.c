#include "data.h"
#include <string.h>

// Définition des tableaux globaux
int T_NLivre[MAX_LIVRES];
char T_Titre[MAX_LIVRES][MAX_TITRE];
int T_Nbr_exemplaires[MAX_LIVRES];
int nb_livres = 0;

int T_Emprunts[MAX_EMPRUNTS][8];
int nb_emprunts = 0;

void init_data() {
    // Initialisation avec quelques données d'exemple
    
    // Livre 1
    T_NLivre[0] = 101;
    strcpy(T_Titre[0], "Le Petit Prince");
    T_Nbr_exemplaires[0] = 5;
    
    // Livre 2
    T_NLivre[1] = 102;
    strcpy(T_Titre[1], "Les Misérables");
    T_Nbr_exemplaires[1] = 3;
    
    // Livre 3
    T_NLivre[2] = 103;
    strcpy(T_Titre[2], "1984");
    T_Nbr_exemplaires[2] = 4;
    
    // Livre 4
    T_NLivre[3] = 104;
    strcpy(T_Titre[3], "L'Étranger");
    T_Nbr_exemplaires[3] = 2;
    
    // Livre 5
    T_NLivre[4] = 105;
    strcpy(T_Titre[4], "Le Seigneur des Anneaux");
    T_Nbr_exemplaires[4] = 6;
    
    nb_livres = 5;
    
    // Emprunt 1: CIN=12345, Livre=101, du 01/10/2024 au 01/11/2024
    T_Emprunts[0][0] = 12345;
    T_Emprunts[0][1] = 101;
    T_Emprunts[0][2] = 1;
    T_Emprunts[0][3] = 10;
    T_Emprunts[0][4] = 2024;
    T_Emprunts[0][5] = 1;
    T_Emprunts[0][6] = 11;
    T_Emprunts[0][7] = 2024;
    
    // Emprunt 2: CIN=67890, Livre=102, du 15/10/2024 au 15/11/2024
    T_Emprunts[1][0] = 67890;
    T_Emprunts[1][1] = 102;
    T_Emprunts[1][2] = 15;
    T_Emprunts[1][3] = 10;
    T_Emprunts[1][4] = 2024;
    T_Emprunts[1][5] = 15;
    T_Emprunts[1][6] = 11;
    T_Emprunts[1][7] = 2024;
    
    // Emprunt 3: CIN=12345, Livre=103, du 20/10/2024 au 20/11/2024
    T_Emprunts[2][0] = 12345;
    T_Emprunts[2][1] = 103;
    T_Emprunts[2][2] = 20;
    T_Emprunts[2][3] = 10;
    T_Emprunts[2][4] = 2024;
    T_Emprunts[2][5] = 20;
    T_Emprunts[2][6] = 11;
    T_Emprunts[2][7] = 2024;
    
    nb_emprunts = 3;
}

// Fonction wrapper pour initialiser_donnees
void initialiser_donnees() {
    init_data();
}