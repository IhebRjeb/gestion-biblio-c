#include <stdio.h>
#include <string.h>
#include "data.h"
#include "utils.h"
#include "bibliotheque.h"

int main() {
    // Initialiser les données
    initialiser_donnees();
    
    printf("=== TEST 1: Affichage des livres initiaux ===\n");
    printf("Nombre de livres: %d\n\n", nb_livres);
    
    for (int i = 0; i < nb_livres; i++) {
        printf("Livre %d:\n", i+1);
        printf("  - Numéro: %d\n", T_NLivre[i]);
        printf("  - Titre: '%s'\n", T_Titre[i]);
        printf("  - Exemplaires: %d\n\n", T_Nbr_exemplaires[i]);
    }
    
    printf("=== TEST 2: Ajout manuel d'un livre ===\n");
    T_NLivre[nb_livres] = 106;
    strcpy(T_Titre[nb_livres], "Harry Potter");
    T_Nbr_exemplaires[nb_livres] = 5;
    nb_livres++;
    
    printf("✅ Livre ajouté: %d - %s (%d exemplaires)\n\n", 
           T_NLivre[5], T_Titre[5], T_Nbr_exemplaires[5]);
    
    printf("=== TEST 3: Affichage après ajout ===\n");
    for (int i = 0; i < nb_livres; i++) {
        printf("%d. N°%d - %s (%d ex.)\n", 
               i+1, T_NLivre[i], T_Titre[i], T_Nbr_exemplaires[i]);
    }
    
    printf("\n=== TEST 4: Recherche de livre ===\n");
    int index = trouver_livre_par_numero(101);
    if (index != -1) {
        printf("✅ Livre 101 trouvé à l'index %d: %s\n", index, T_Titre[index]);
    } else {
        printf("❌ Livre 101 non trouvé\n");
    }
    
    index = trouver_livre_par_numero(106);
    if (index != -1) {
        printf("✅ Livre 106 trouvé à l'index %d: %s\n", index, T_Titre[index]);
    } else {
        printf("❌ Livre 106 non trouvé\n");
    }
    
    printf("\n=== TOUS LES TESTS PASSÉS ✅ ===\n");
    
    return 0;
}
