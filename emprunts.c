#include <stdio.h>
#include <string.h>
#include "emprunts.h"
#include "bibliotheque.h"
#include "data.h"
#include "utils.h"

int compter_emprunts_adherent(int cin) {
    int compte = 0;
    for (int i = 0; i < nb_emprunts; i++) {
        if (T_Emprunts[i][0] == cin) {
            compte++;
        }
    }
    return compte;
}

int livre_disponible(int n_livre) {
    int index = trouver_livre_par_numero(n_livre);
    if (index == -1) return 0;
    
    int empruntes = compter_exemplaires_empruntes(n_livre);
    return (T_Nbr_exemplaires[index] - empruntes) > 0;
}

void trouver_date_retour_proche(int n_livre, int *j, int *m, int *a) {
    *j = *m = *a = 0;
    int trouve = 0;
    
    for (int i = 0; i < nb_emprunts; i++) {
        if (T_Emprunts[i][1] == n_livre) {
            if (!trouve || comparer_dates(T_Emprunts[i][5], T_Emprunts[i][6], 
                                         T_Emprunts[i][7], *j, *m, *a) < 0) {
                *j = T_Emprunts[i][5];
                *m = T_Emprunts[i][6];
                *a = T_Emprunts[i][7];
                trouve = 1;
            }
        }
    }
}

void ajouter_emprunt() {
    clear_screen();
    printf("\n╔════════════════════════════════════════════════════════════╗\n");
    printf("║          ➕ NOUVEL EMPRUNT                                 ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n\n");
    
    if (nb_emprunts >= MAX_EMPRUNTS) {
        printf("❌ Capacité maximale d'emprunts atteinte.\n");
        pause();
        return;
    }
    
    int cin = saisir_entier("N° CIN de l'adhérent: ");
    
    if (compter_emprunts_adherent(cin) >= 7) {
        printf("❌ Cet adhérent a déjà 7 livres empruntés (maximum autorisé).\n");
        pause();
        return;
    }
    
    int n_livre = saisir_entier("N° du livre: ");
    
    if (trouver_livre_par_numero(n_livre) == -1) {
        printf("❌ Ce livre n'existe pas.\n");
        pause();
        return;
    }
    
    if (!livre_disponible(n_livre)) {
        printf("❌ Aucun exemplaire disponible.\n");
        int j, m, a;
        trouver_date_retour_proche(n_livre, &j, &m, &a);
        if (j != 0) {
            printf("📅 Prochaine date de retour prévue: %02d/%02d/%d\n", j, m, a);
        }
        pause();
        return;
    }
    
    int j1, m1, a1;
    while (1) {
        printf("\nDate d'emprunt:\n");
        j1 = saisir_entier("  Jour: ");
        m1 = saisir_entier("  Mois: ");
        a1 = saisir_entier("  Année: ");
        
        if (date_valide(j1, m1, a1)) break;
        printf("❌ Date invalide.\n");
    }
    
    // Calculer la date de retour (1 mois)
    int j2 = j1, m2 = m1, a2 = a1;
    ajouter_mois(&j2, &m2, &a2);
    
    printf("\n📅 Date de retour prévue: %02d/%02d/%d\n", j2, m2, a2);
    
    // Enregistrer l'emprunt
    T_Emprunts[nb_emprunts][0] = cin;
    T_Emprunts[nb_emprunts][1] = n_livre;
    T_Emprunts[nb_emprunts][2] = j1;
    T_Emprunts[nb_emprunts][3] = m1;
    T_Emprunts[nb_emprunts][4] = a1;
    T_Emprunts[nb_emprunts][5] = j2;
    T_Emprunts[nb_emprunts][6] = m2;
    T_Emprunts[nb_emprunts][7] = a2;
    nb_emprunts++;
    
    printf("\n✅ Emprunt enregistré avec succès!\n");
    pause();
}

void consulter_emprunts_adherent() {
    clear_screen();
    printf("\n╔════════════════════════════════════════════════════════════╗\n");
    printf("║          👤 EMPRUNTS D'UN ADHÉRENT                        ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n\n");
    
    int cin = saisir_entier("N° CIN de l'adhérent: ");
    
    printf("\n%-10s %-30s %-15s %-15s\n", 
           "N° Livre", "Titre", "Date emprunt", "Date retour");
    printf("───────────────────────────────────────────────────────────────────────\n");
    
    int trouve = 0;
    for (int i = 0; i < nb_emprunts; i++) {
        if (T_Emprunts[i][0] == cin) {
            int index = trouver_livre_par_numero(T_Emprunts[i][1]);
            char titre[MAX_TITRE] = "Inconnu";
            if (index != -1) {
                int len = strlen(T_Titre[index]);
                if (len > 28) {
                    strncpy(titre, T_Titre[index], 27);
                    titre[27] = '\0';
                    strcat(titre, "...");
                } else {
                    strcpy(titre, T_Titre[index]);
                }
            }
            
            printf("%-10d %-30s %02d/%02d/%d     %02d/%02d/%d\n",
                   T_Emprunts[i][1], titre,
                   T_Emprunts[i][2], T_Emprunts[i][3], T_Emprunts[i][4],
                   T_Emprunts[i][5], T_Emprunts[i][6], T_Emprunts[i][7]);
            trouve = 1;
        }
    }
    
    if (!trouve) {
        printf("❌ Aucun emprunt pour cet adhérent.\n");
    } else {
        printf("\n✅ Total: %d emprunt(s)\n", compter_emprunts_adherent(cin));
    }
    
    pause();
}

void enregistrer_retour() {
    clear_screen();
    printf("\n╔════════════════════════════════════════════════════════════╗\n");
    printf("║          📥 ENREGISTRER UN RETOUR                         ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n\n");
    
    int cin = saisir_entier("N° CIN de l'adhérent: ");
    int n_livre = saisir_entier("N° du livre: ");
    
    int index = -1;
    for (int i = 0; i < nb_emprunts; i++) {
        if (T_Emprunts[i][0] == cin && T_Emprunts[i][1] == n_livre) {
            index = i;
            break;
        }
    }
    
    if (index == -1) {
        printf("❌ Aucun emprunt trouvé pour cet adhérent et ce livre.\n");
        pause();
        return;
    }
    
    printf("\n📖 Livre trouvé. Date d'emprunt: %02d/%02d/%d\n",
           T_Emprunts[index][2], T_Emprunts[index][3], T_Emprunts[index][4]);
    printf("📅 Date de retour prévue: %02d/%02d/%d\n",
           T_Emprunts[index][5], T_Emprunts[index][6], T_Emprunts[index][7]);
    
    // Supprimer l'emprunt
    for (int i = index; i < nb_emprunts - 1; i++) {
        for (int j = 0; j < 8; j++) {
            T_Emprunts[i][j] = T_Emprunts[i + 1][j];
        }
    }
    nb_emprunts--;
    
    printf("\n✅ Retour enregistré avec succès!\n");
    pause();
}

void afficher_emprunts_en_cours() {
    clear_screen();
    printf("\n╔════════════════════════════════════════════════════════════╗\n");
    printf("║          📋 TOUS LES EMPRUNTS EN COURS                    ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n\n");
    
    if (nb_emprunts == 0) {
        printf("❌ Aucun emprunt en cours.\n");
        pause();
        return;
    }
    
    printf("%-10s %-10s %-30s %-15s %-15s\n", 
           "CIN", "N° Livre", "Titre", "Date emprunt", "Date retour");
    printf("─────────────────────────────────────────────────────────────────────────────\n");
    
    for (int i = 0; i < nb_emprunts; i++) {
        int index = trouver_livre_par_numero(T_Emprunts[i][1]);
        char titre[MAX_TITRE] = "Inconnu";
        if (index != -1) {
            int len = strlen(T_Titre[index]);
            if (len > 28) {
                strncpy(titre, T_Titre[index], 27);
                titre[27] = '\0';
                strcat(titre, "...");
            } else {
                strcpy(titre, T_Titre[index]);
            }
        }
        
        printf("%-10d %-10d %-30s %02d/%02d/%d     %02d/%02d/%d\n",
               T_Emprunts[i][0], T_Emprunts[i][1], titre,
               T_Emprunts[i][2], T_Emprunts[i][3], T_Emprunts[i][4],
               T_Emprunts[i][5], T_Emprunts[i][6], T_Emprunts[i][7]);
    }
    
    printf("\n✅ Total: %d emprunt(s) en cours\n", nb_emprunts);
    pause();
}

void afficher_livres_en_retard() {
    clear_screen();
    printf("\n╔════════════════════════════════════════════════════════════╗\n");
    printf("║          ⚠️  LIVRES EN RETARD                              ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n\n");
    
    int j, m, a;
    printf("Date de référence:\n");
    while (1) {
        j = saisir_entier("  Jour: ");
        m = saisir_entier("  Mois: ");
        a = saisir_entier("  Année: ");
        
        if (date_valide(j, m, a)) break;
        printf("❌ Date invalide.\n");
    }
    
    printf("\n%-10s %-10s %-30s %-15s\n", 
           "CIN", "N° Livre", "Titre", "Date retour");
    printf("───────────────────────────────────────────────────────────────────\n");
    
    int compte = 0;
    for (int i = 0; i < nb_emprunts; i++) {
        if (comparer_dates(T_Emprunts[i][5], T_Emprunts[i][6], 
                          T_Emprunts[i][7], j, m, a) < 0) {
            int index = trouver_livre_par_numero(T_Emprunts[i][1]);
            char titre[MAX_TITRE] = "Inconnu";
            if (index != -1) {
                int len = strlen(T_Titre[index]);
                if (len > 28) {
                    strncpy(titre, T_Titre[index], 27);
                    titre[27] = '\0';
                    strcat(titre, "...");
                } else {
                    strcpy(titre, T_Titre[index]);
                }
            }
            
            printf("%-10d %-10d %-30s %02d/%02d/%d\n",
                   T_Emprunts[i][0], T_Emprunts[i][1], titre,
                   T_Emprunts[i][5], T_Emprunts[i][6], T_Emprunts[i][7]);
            compte++;
        }
    }
    
    if (compte == 0) {
        printf("✅ Aucun livre en retard.\n");
    } else {
        printf("\n⚠️  %d livre(s) en retard\n", compte);
    }
    
    pause();
}

void afficher_emprunts_date() {
    clear_screen();
    printf("\n╔════════════════════════════════════════════════════════════╗\n");
    printf("║          📅 EMPRUNTS POUR UNE DATE PRÉCISE               ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n\n");
    
    int j, m, a;
    printf("Date de retour prévue:\n");
    while (1) {
        j = saisir_entier("  Jour: ");
        m = saisir_entier("  Mois: ");
        a = saisir_entier("  Année: ");
        
        if (date_valide(j, m, a)) break;
        printf("❌ Date invalide.\n");
    }
    
    printf("\n%-10s %-10s %-30s %-15s\n", 
           "CIN", "N° Livre", "Titre", "Date emprunt");
    printf("───────────────────────────────────────────────────────────────────\n");
    
    int compte = 0;
    for (int i = 0; i < nb_emprunts; i++) {
        if (T_Emprunts[i][5] == j && T_Emprunts[i][6] == m && 
            T_Emprunts[i][7] == a) {
            int index = trouver_livre_par_numero(T_Emprunts[i][1]);
            char titre[MAX_TITRE] = "Inconnu";
            if (index != -1) {
                int len = strlen(T_Titre[index]);
                if (len > 28) {
                    strncpy(titre, T_Titre[index], 27);
                    titre[27] = '\0';
                    strcat(titre, "...");
                } else {
                    strcpy(titre, T_Titre[index]);
                }
            }
            
            printf("%-10d %-10d %-30s %02d/%02d/%d\n",
                   T_Emprunts[i][0], T_Emprunts[i][1], titre,
                   T_Emprunts[i][2], T_Emprunts[i][3], T_Emprunts[i][4]);
            compte++;
        }
    }
    
    if (compte == 0) {
        printf("❌ Aucun emprunt pour cette date.\n");
    } else {
        printf("\n✅ %d emprunt(s) trouvé(s)\n", compte);
    }
    
    pause();
}

void supprimer_emprunts_periode() {
    clear_screen();
    printf("\n╔════════════════════════════════════════════════════════════╗\n");
    printf("║          🗑️  SUPPRIMER EMPRUNTS PAR PÉRIODE               ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n\n");
    
    int j1, m1, a1, j2, m2, a2;
    
    printf("Date de début:\n");
    while (1) {
        j1 = saisir_entier("  Jour: ");
        m1 = saisir_entier("  Mois: ");
        a1 = saisir_entier("  Année: ");
        
        if (date_valide(j1, m1, a1)) break;
        printf("❌ Date invalide.\n");
    }
    
    printf("\nDate de fin:\n");
    while (1) {
        j2 = saisir_entier("  Jour: ");
        m2 = saisir_entier("  Mois: ");
        a2 = saisir_entier("  Année: ");
        
        if (date_valide(j2, m2, a2)) {
            if (comparer_dates(j1, m1, a1, j2, m2, a2) <= 0) break;
            printf("❌ La date de fin doit être après la date de début.\n");
        } else {
            printf("❌ Date invalide.\n");
        }
    }
    
    // Afficher les emprunts concernés
    printf("\n📋 Emprunts dans cette période:\n");
    printf("%-10s %-10s %-30s %-15s\n", 
           "CIN", "N° Livre", "Titre", "Date emprunt");
    printf("───────────────────────────────────────────────────────────────────\n");
    
    int compte = 0;
    for (int i = 0; i < nb_emprunts; i++) {
        if (comparer_dates(T_Emprunts[i][2], T_Emprunts[i][3], 
                          T_Emprunts[i][4], j1, m1, a1) >= 0 &&
            comparer_dates(T_Emprunts[i][2], T_Emprunts[i][3], 
                          T_Emprunts[i][4], j2, m2, a2) <= 0) {
            int index = trouver_livre_par_numero(T_Emprunts[i][1]);
            char titre[MAX_TITRE] = "Inconnu";
            if (index != -1) {
                strcpy(titre, T_Titre[index]);
            }
            
            printf("%-10d %-10d %-30s %02d/%02d/%d\n",
                   T_Emprunts[i][0], T_Emprunts[i][1], titre,
                   T_Emprunts[i][2], T_Emprunts[i][3], T_Emprunts[i][4]);
            compte++;
        }
    }
    
    if (compte == 0) {
        printf("❌ Aucun emprunt dans cette période.\n");
        pause();
        return;
    }
    
    printf("\n⚠️  %d emprunt(s) seront supprimés.\n", compte);
    printf("Confirmer? (o/n): ");
    char confirm;
    scanf(" %c", &confirm);
    vider_buffer();
    
    if (confirm == 'o' || confirm == 'O') {
        int i = 0;
        while (i < nb_emprunts) {
            if (comparer_dates(T_Emprunts[i][2], T_Emprunts[i][3], 
                              T_Emprunts[i][4], j1, m1, a1) >= 0 &&
                comparer_dates(T_Emprunts[i][2], T_Emprunts[i][3], 
                              T_Emprunts[i][4], j2, m2, a2) <= 0) {
                for (int j = i; j < nb_emprunts - 1; j++) {
                    for (int k = 0; k < 8; k++) {
                        T_Emprunts[j][k] = T_Emprunts[j + 1][k];
                    }
                }
                nb_emprunts--;
            } else {
                i++;
            }
        }
        printf("\n✅ Suppression effectuée!\n");
    } else {
        printf("\n❌ Suppression annulée.\n");
    }
    
    pause();
}

void menu_emprunts() {
    int choix;
    
    do {
        clear_screen();
        printf("\n╔════════════════════════════════════════════════════════════╗\n");
        printf("║          📖 GESTION DES EMPRUNTS                          ║\n");
        printf("╚════════════════════════════════════════════════════════════╝\n\n");
        printf("  1. Ajouter un emprunt\n");
        printf("  2. Consulter les emprunts d'un adhérent\n");
        printf("  3. Enregistrer un retour\n");
        printf("  4. Afficher tous les emprunts en cours\n");
        printf("  5. Afficher les livres en retard\n");
        printf("  6. Emprunts prévus pour une date précise\n");
        printf("  7. Supprimer des emprunts par période\n");
        printf("  0. Retour au menu principal\n");
        printf("\n─────────────────────────────────────────────────────────────\n");
        
        choix = saisir_entier("Votre choix: ");
        
        switch (choix) {
            case 1: ajouter_emprunt(); break;
            case 2: consulter_emprunts_adherent(); break;
            case 3: enregistrer_retour(); break;
            case 4: afficher_emprunts_en_cours(); break;
            case 5: afficher_livres_en_retard(); break;
            case 6: afficher_emprunts_date(); break;
            case 7: supprimer_emprunts_periode(); break;
            case 0: break;
            default: 
                printf("❌ Choix invalide.\n");
                pause();
        }
    } while (choix != 0);
}