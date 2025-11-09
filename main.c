#include <stdio.h>
#include "data.h"
#include "utils.h"
#include "bibliotheque.h"
#include "emprunts.h"
#include "stats.h"

void afficher_menu_principal() {
    printf("\n╔══════════════════════════════════════════════════════════════════╗\n");
    printf("║                                                                  ║\n");
    printf("║        📚 SYSTÈME DE GESTION DE BIBLIOTHÈQUE 📚                  ║\n");
    printf("║                                                                  ║\n");
    printf("╚══════════════════════════════════════════════════════════════════╝\n\n");
    
    printf("  ┌──────────────────────────────────────────────────────────┐\n");
    printf("  │  1️⃣   Gestion de la bibliothèque                         │\n");
    printf("  │  2️⃣   Gestion des emprunts                               │\n");
    printf("  │  3️⃣   Statistiques                                       │\n");
    printf("  │  0️⃣   Quitter                                            │\n");
    printf("  └──────────────────────────────────────────────────────────┘\n");
}

int main() {
    int choix;
    
    // Initialiser les données
    initialiser_donnees();
    
    printf("\n╔══════════════════════════════════════════════════════════════════╗\n");
    printf("║                    BIENVENUE                                     ║\n");
    printf("╚══════════════════════════════════════════════════════════════════╝\n");
    printf("\n✅ Données chargées avec succès !\n");
    printf("   📚 %d livres\n", nb_livres);
    printf("   📖 %d emprunts\n", nb_emprunts);
    pause();
    
    do {
        clear_screen();
        afficher_menu_principal();
        
        printf("\n┌─────────────────────────────────────────┐\n");
        choix = saisir_entier("│ Votre choix : ");
        printf("└─────────────────────────────────────────┘\n");
        
        switch(choix) {
            case 1:
                menu_bibliotheque();
                break;
            case 2:
                menu_emprunts();
                break;
            case 3:
                menu_statistiques();
                break;
            case 0:
                clear_screen();
                printf("\n╔══════════════════════════════════════════════════════════════════╗\n");
                printf("║                  👋 MERCI ET À BIENTÔT !                         ║\n");
                printf("╚══════════════════════════════════════════════════════════════════╝\n\n");
                break;
            default:
                printf("\n❌ Choix invalide ! Veuillez choisir entre 0 et 3.\n");
                pause();
        }
    } while(choix != 0);
    
    return 0;
}