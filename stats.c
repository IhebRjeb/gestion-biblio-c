#include <stdio.h>
#include <string.h>
#include "stats.h"
#include "data.h"
#include "utils.h"
#include "bibliotheque.h"

void afficher_stats_generales() {
    clear_screen();
    printf("\n╔══════════════════════════════════════════════════════════════════╗\n");
    printf("║           📊 STATISTIQUES GÉNÉRALES                              ║\n");
    printf("╚══════════════════════════════════════════════════════════════════╝\n\n");
    
    // Compter les adhérents uniques
    int adherents[MAX_EMPRUNTS];
    int nb_adherents = 0;
    
    for (int i = 0; i < nb_emprunts; i++) {
        int cin = T_Emprunts[i][0];
        int existe = 0;
        
        for (int j = 0; j < nb_adherents; j++) {
            if (adherents[j] == cin) {
                existe = 1;
                break;
            }
        }
        
        if (!existe) {
            adherents[nb_adherents++] = cin;
        }
    }
    
    printf("┌──────────────────────────────────────┬──────────┐\n");
    printf("│ Statistique                          │ Valeur   │\n");
    printf("├──────────────────────────────────────┼──────────┤\n");
    printf("│ 📚 Nombre total de livres            │ %-8d │\n", nb_livres);
    printf("│ 👥 Nombre total d'adhérents          │ %-8d │\n", nb_adherents);
    printf("│ 📖 Nombre total d'emprunts           │ %-8d │\n", nb_emprunts);
    printf("└──────────────────────────────────────┴──────────┘\n");
    
    pause();
}

void livres_plus_empruntes() {
    clear_screen();
    printf("\n╔══════════════════════════════════════════════════════════════════╗\n");
    printf("║           🏆 LIVRE(S) LE(S) PLUS EMPRUNTÉ(S)                     ║\n");
    printf("╚══════════════════════════════════════════════════════════════════╝\n\n");
    
    if (nb_livres == 0) {
        printf("❌ Aucun livre dans la bibliothèque.\n");
        pause();
        return;
    }
    
    // Compter les emprunts par livre
    int compteurs[MAX_LIVRES] = {0};
    
    for (int i = 0; i < nb_emprunts; i++) {
        int n_livre = T_Emprunts[i][1];
        int index = trouver_livre_par_numero(n_livre);
        if (index != -1) {
            compteurs[index]++;
        }
    }
    
    // Trouver le maximum
    int max_emprunts = 0;
    for (int i = 0; i < nb_livres; i++) {
        if (compteurs[i] > max_emprunts) {
            max_emprunts = compteurs[i];
        }
    }
    
    if (max_emprunts == 0) {
        printf("❌ Aucun emprunt enregistré.\n");
        pause();
        return;
    }
    
    printf("🏆 Maximum d'emprunts : %d\n\n", max_emprunts);
    printf("┌─────────┬──────────────────────────────────────────┬──────────┐\n");
    printf("│ N°Livre │ Titre                                    │ Emprunts │\n");
    printf("├─────────┼──────────────────────────────────────────┼──────────┤\n");
    
    for (int i = 0; i < nb_livres; i++) {
        if (compteurs[i] == max_emprunts) {
            printf("│ %-7d │ %-40s │ %-8d │\n", 
                   T_NLivre[i], T_Titre[i], compteurs[i]);
        }
    }
    
    printf("└─────────┴──────────────────────────────────────────┴──────────┘\n");
    pause();
}

void livres_jamais_empruntes() {
    clear_screen();
    printf("\n╔══════════════════════════════════════════════════════════════════╗\n");
    printf("║           📕 LIVRE(S) JAMAIS EMPRUNTÉ(S)                         ║\n");
    printf("╚══════════════════════════════════════════════════════════════════╝\n\n");
    
    if (nb_livres == 0) {
        printf("❌ Aucun livre dans la bibliothèque.\n");
        pause();
        return;
    }
    
    int count = 0;
    printf("┌─────────┬──────────────────────────────────────────┬─────────────┐\n");
    printf("│ N°Livre │ Titre                                    │ Exemplaires │\n");
    printf("├─────────┼──────────────────────────────────────────┼─────────────┤\n");
    
    for (int i = 0; i < nb_livres; i++) {
        int emprunte = 0;
        
        for (int j = 0; j < nb_emprunts; j++) {
            if (T_Emprunts[j][1] == T_NLivre[i]) {
                emprunte = 1;
                break;
            }
        }
        
        if (!emprunte) {
            printf("│ %-7d │ %-40s │ %-11d │\n", 
                   T_NLivre[i], T_Titre[i], T_Nbr_exemplaires[i]);
            count++;
        }
    }
    
    printf("└─────────┴──────────────────────────────────────────┴─────────────┘\n");
    
    if (count == 0) {
        printf("\n✅ Tous les livres ont été empruntés au moins une fois !\n");
    } else {
        printf("\n📊 Total : %d livre(s) jamais emprunté(s)\n", count);
    }
    
    pause();
}

void livres_plus_empruntes_periode() {
    clear_screen();
    printf("\n╔══════════════════════════════════════════════════════════════════╗\n");
    printf("║      🏆 LIVRE(S) PLUS EMPRUNTÉ(S) SUR UNE PÉRIODE               ║\n");
    printf("╚══════════════════════════════════════════════════════════════════╝\n\n");
    
    printf("📅 Date de début :\n");
    int j1, m1, a1;
    do {
        j1 = saisir_entier("   Jour : ");
        m1 = saisir_entier("   Mois : ");
        a1 = saisir_entier("   Année : ");
        if (!date_valide(j1, m1, a1)) {
            printf("❌ Date invalide !\n");
        }
    } while (!date_valide(j1, m1, a1));
    
    printf("\n📅 Date de fin :\n");
    int j2, m2, a2;
    do {
        j2 = saisir_entier("   Jour : ");
        m2 = saisir_entier("   Mois : ");
        a2 = saisir_entier("   Année : ");
        if (!date_valide(j2, m2, a2)) {
            printf("❌ Date invalide !\n");
        } else if (comparer_dates(j1, m1, a1, j2, m2, a2) > 0) {
            printf("❌ La date de fin doit être après la date de début !\n");
        }
    } while (!date_valide(j2, m2, a2) || comparer_dates(j1, m1, a1, j2, m2, a2) > 0);
    
    // Compter les emprunts dans la période
    int compteurs[MAX_LIVRES] = {0};
    
    for (int i = 0; i < nb_emprunts; i++) {
        int je = T_Emprunts[i][2];
        int me = T_Emprunts[i][3];
        int ae = T_Emprunts[i][4];
        
        // Vérifier si l'emprunt est dans la période
        if (comparer_dates(je, me, ae, j1, m1, a1) >= 0 &&
            comparer_dates(je, me, ae, j2, m2, a2) <= 0) {
            int n_livre = T_Emprunts[i][1];
            int index = trouver_livre_par_numero(n_livre);
            if (index != -1) {
                compteurs[index]++;
            }
        }
    }
    
    // Trouver le maximum
    int max_emprunts = 0;
    for (int i = 0; i < nb_livres; i++) {
        if (compteurs[i] > max_emprunts) {
            max_emprunts = compteurs[i];
        }
    }
    
    printf("\n📊 Période : ");
    afficher_date(j1, m1, a1);
    printf(" → ");
    afficher_date(j2, m2, a2);
    printf("\n");
    
    if (max_emprunts == 0) {
        printf("\n❌ Aucun emprunt dans cette période.\n");
        pause();
        return;
    }
    
    printf("\n🏆 Maximum d'emprunts : %d\n\n", max_emprunts);
    printf("┌─────────┬──────────────────────────────────────────┬──────────┐\n");
    printf("│ N°Livre │ Titre                                    │ Emprunts │\n");
    printf("├─────────┼──────────────────────────────────────────┼──────────┤\n");
    
    for (int i = 0; i < nb_livres; i++) {
        if (compteurs[i] == max_emprunts) {
            printf("│ %-7d │ %-40s │ %-8d │\n", 
                   T_NLivre[i], T_Titre[i], compteurs[i]);
        }
    }
    
    printf("└─────────┴──────────────────────────────────────────┴──────────┘\n");
    pause();
}

void adherents_plus_frequents() {
    clear_screen();
    printf("\n╔══════════════════════════════════════════════════════════════════╗\n");
    printf("║           👥 ADHÉRENT(S) LE(S) PLUS FRÉQUENT(S)                  ║\n");
    printf("╚══════════════════════════════════════════════════════════════════╝\n\n");
    
    if (nb_emprunts == 0) {
        printf("❌ Aucun emprunt enregistré.\n");
        pause();
        return;
    }
    
    // Compter les emprunts par adhérent
    typedef struct {
        int cin;
        int count;
    } AdherentStat;
    
    AdherentStat stats[MAX_EMPRUNTS];
    int nb_adherents = 0;
    
    for (int i = 0; i < nb_emprunts; i++) {
        int cin = T_Emprunts[i][0];
        int trouve = 0;
        
        for (int j = 0; j < nb_adherents; j++) {
            if (stats[j].cin == cin) {
                stats[j].count++;
                trouve = 1;
                break;
            }
        }
        
        if (!trouve) {
            stats[nb_adherents].cin = cin;
            stats[nb_adherents].count = 1;
            nb_adherents++;
        }
    }
    
    // Trouver le maximum
    int max_emprunts = 0;
    for (int i = 0; i < nb_adherents; i++) {
        if (stats[i].count > max_emprunts) {
            max_emprunts = stats[i].count;
        }
    }
    
    printf("🏆 Maximum d'emprunts : %d\n\n", max_emprunts);
    printf("┌──────────────┬──────────┐\n");
    printf("│ N° CIN       │ Emprunts │\n");
    printf("├──────────────┼──────────┤\n");
    
    for (int i = 0; i < nb_adherents; i++) {
        if (stats[i].count == max_emprunts) {
            printf("│ %-12d │ %-8d │\n", stats[i].cin, stats[i].count);
        }
    }
    
    printf("└──────────────┴──────────┘\n");
    pause();
}

void menu_statistiques() {
    int choix;
    
    do {
        clear_screen();
        printf("\n╔══════════════════════════════════════════════════════════════════╗\n");
        printf("║              📊 STATISTIQUES                                     ║\n");
        printf("╚══════════════════════════════════════════════════════════════════╝\n\n");
        
        printf("  1️⃣  Statistiques générales\n");
        printf("  2️⃣  Livre(s) le(s) plus emprunté(s)\n");
        printf("  3️⃣  Livre(s) jamais emprunté(s)\n");
        printf("  4️⃣  Livre(s) plus emprunté(s) sur une période\n");
        printf("  5️⃣  Adhérent(s) le(s) plus fréquent(s)\n");
        printf("  0️⃣  Retour au menu principal\n");
        
        printf("\n┌─────────────────────────────────────────┐\n");
        choix = saisir_entier("│ Votre choix : ");
        printf("└─────────────────────────────────────────┘\n");
        
        switch(choix) {
            case 1: afficher_stats_generales(); break;
            case 2: livres_plus_empruntes(); break;
            case 3: livres_jamais_empruntes(); break;
            case 4: livres_plus_empruntes_periode(); break;
            case 5: adherents_plus_frequents(); break;
            case 0: printf("\n↩️  Retour au menu principal...\n"); break;
            default: 
                printf("\n❌ Choix invalide !\n");
                pause();
        }
    } while(choix != 0);
}