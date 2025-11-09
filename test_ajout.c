#include <stdio.h>
#include <string.h>
#include "data.h"
#include "utils.h"

int main() {
    initialiser_donnees();
    
    printf("=== TEST AJOUT LIVRE INTERACTIF ===\n\n");
    
    // Simuler saisir_entier pour le numéro
    printf("📖 Test saisie numéro (tapez 200): ");
    int n_livre;
    scanf("%d", &n_livre);
    printf("✅ Numéro saisi: %d\n", n_livre);
    
    // CRUCIAL: Vider le buffer après scanf
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    
    // Saisir le titre
    char titre[50];
    printf("\n📝 Test saisie titre (tapez 'Test Livre'): ");
    if (fgets(titre, 50, stdin) != NULL) {
        // Retirer le \n
        titre[strcspn(titre, "\n")] = 0;
        printf("✅ Titre saisi: '%s'\n", titre);
        printf("✅ Longueur: %zu caractères\n", strlen(titre));
    } else {
        printf("❌ Erreur de saisie du titre\n");
    }
    
    // Saisir le nombre d'exemplaires
    printf("\n📚 Test saisie exemplaires (tapez 7): ");
    int nb_ex;
    scanf("%d", &nb_ex);
    printf("✅ Exemplaires saisis: %d\n", nb_ex);
    
    printf("\n=== RÉSUMÉ ===\n");
    printf("Numéro: %d\n", n_livre);
    printf("Titre: '%s'\n", titre);
    printf("Exemplaires: %d\n", nb_ex);
    
    if (strlen(titre) > 0) {
        printf("\n✅ TEST RÉUSSI - Le titre est correctement saisi\n");
    } else {
        printf("\n❌ TEST ÉCHOUÉ - Le titre est vide\n");
    }
    
    return 0;
}
