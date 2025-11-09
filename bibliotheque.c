#include <stdio.h>
#include <string.h>
#include "bibliotheque.h"
#include "data.h"
#include "utils.h"

int trouver_livre_par_numero(int n_livre) {
    for (int i = 0; i < nb_livres; i++) {
        if (T_NLivre[i] == n_livre) {
            return i;
        }
    }
    return -1;
}

int compter_exemplaires_empruntes(int n_livre) {
    int count = 0;
    for (int i = 0; i < nb_emprunts; i++) {
        if (T_Emprunts[i][1] == n_livre) {
            count++;
        }
    }
    return count;
}

void afficher_tous_livres() {
    clear_screen();
    printf("\n╔══════════════════════════════════════════════════════════════════╗\n");
    printf("║           📚 LISTE DE TOUS LES LIVRES                           ║\n");
    printf("╚══════════════════════════════════════════════════════════════════╝\n\n");
    
    if (nb_livres == 0) {
        printf("❌ Aucun livre dans la bibliothèque.\n");
        pause();
        return;
    }
    
    printf("┌─────────┬──────────────────────────────────────────┬─────────────┐\n");
    printf("│ N°Livre │ Titre                                    │ Exemplaires │\n");
    printf("├─────────┼──────────────────────────────────────────┼─────────────┤\n");
    
    for (int i = 0; i < nb_livres; i++) {
        printf("│ %-7d │ %-40s │ %-11d │\n", 
               T_NLivre[i], T_Titre[i], T_Nbr_exemplaires[i]);
    }
    
    printf("└─────────┴──────────────────────────────────────────┴─────────────┘\n");
    printf("\n📊 Total : %d livre(s)\n", nb_livres);
    pause();
}

void ajouter_livre() {
    clear_screen();
    printf("\n╔══════════════════════════════════════════════════════════════════╗\n");
    printf("║           ➕ AJOUTER UN NOUVEAU LIVRE                            ║\n");
    printf("╚══════════════════════════════════════════════════════════════════╝\n\n");
    
    if (nb_livres >= MAX_LIVRES) {
        printf("❌ La bibliothèque est pleine (maximum %d livres).\n", MAX_LIVRES);
        pause();
        return;
    }
    
    int n_livre = saisir_entier("📖 Numéro du livre : ");
    
    // Vérifier si le numéro existe déjà
    if (trouver_livre_par_numero(n_livre) != -1) {
        printf("❌ Un livre avec ce numéro existe déjà.\n");
        pause();
        return;
    }
    
    printf("📝 Titre du livre : ");
    if (fgets(T_Titre[nb_livres], MAX_TITRE, stdin) == NULL) {
        printf("❌ Erreur de saisie.\n");
        pause();
        return;
    }
    // Retirer le caractère de nouvelle ligne
    size_t len = strlen(T_Titre[nb_livres]);
    if (len > 0 && T_Titre[nb_livres][len-1] == '\n') {
        T_Titre[nb_livres][len-1] = '\0';
    }
    
    // Vérifier que le titre n'est pas vide
    if (strlen(T_Titre[nb_livres]) == 0) {
        printf("❌ Le titre ne peut pas être vide.\n");
        pause();
        return;
    }
    
    int nb_exemplaires;
    do {
        nb_exemplaires = saisir_entier("📚 Nombre d'exemplaires : ");
        if (nb_exemplaires <= 0) {
            printf("❌ Le nombre d'exemplaires doit être positif.\n");
        }
    } while (nb_exemplaires <= 0);
    
    // Ajouter le livre
    T_NLivre[nb_livres] = n_livre;
    T_Nbr_exemplaires[nb_livres] = nb_exemplaires;
    nb_livres++;
    
    printf("\n✅ Livre ajouté avec succès !\n");
    pause();
}

void supprimer_livre() {
    clear_screen();
    printf("\n╔══════════════════════════════════════════════════════════════════╗\n");
    printf("║           🗑️  SUPPRIMER UN LIVRE                                 ║\n");
    printf("╚══════════════════════════════════════════════════════════════════╝\n\n");
    
    if (nb_livres == 0) {
        printf("❌ Aucun livre dans la bibliothèque.\n");
        pause();
        return;
    }
    
    int n_livre = saisir_entier("📖 Numéro du livre à supprimer : ");
    int index = trouver_livre_par_numero(n_livre);
    
    if (index == -1) {
        printf("❌ Livre non trouvé.\n");
        pause();
        return;
    }
    
    // Vérifier si le livre est emprunté
    int empruntes = compter_exemplaires_empruntes(n_livre);
    if (empruntes > 0) {
        printf("❌ Impossible de supprimer : %d exemplaire(s) emprunté(s).\n", empruntes);
        pause();
        return;
    }
    
    printf("\n📚 Livre à supprimer :\n");
    printf("   N° %d - %s (%d exemplaires)\n", 
           T_NLivre[index], T_Titre[index], T_Nbr_exemplaires[index]);
    
    printf("\n⚠️  Êtes-vous sûr ? (1=Oui, 0=Non) : ");
    int confirm = saisir_entier("");
    
    if (confirm != 1) {
        printf("❌ Suppression annulée.\n");
        pause();
        return;
    }
    
    // Décaler les éléments
    for (int i = index; i < nb_livres - 1; i++) {
        T_NLivre[i] = T_NLivre[i + 1];
        strcpy(T_Titre[i], T_Titre[i + 1]);
        T_Nbr_exemplaires[i] = T_Nbr_exemplaires[i + 1];
    }
    
    nb_livres--;
    printf("\n✅ Livre supprimé avec succès !\n");
    pause();
}

void modifier_exemplaires() {
    clear_screen();
    printf("\n╔══════════════════════════════════════════════════════════════════╗\n");
    printf("║           ✏️  MODIFIER NOMBRE D'EXEMPLAIRES                      ║\n");
    printf("╚══════════════════════════════════════════════════════════════════╝\n\n");
    
    int n_livre = saisir_entier("📖 Numéro du livre : ");
    int index = trouver_livre_par_numero(n_livre);
    
    if (index == -1) {
        printf("❌ Livre non trouvé.\n");
        pause();
        return;
    }
    
    int empruntes = compter_exemplaires_empruntes(n_livre);
    
    printf("\n📚 Livre : %s\n", T_Titre[index]);
    printf("   Exemplaires actuels : %d\n", T_Nbr_exemplaires[index]);
    printf("   Exemplaires empruntés : %d\n", empruntes);
    printf("   Exemplaires disponibles : %d\n", T_Nbr_exemplaires[index] - empruntes);
    
    int nouveau_nb;
    do {
        nouveau_nb = saisir_entier("\n📚 Nouveau nombre d'exemplaires : ");
        if (nouveau_nb < empruntes) {
            printf("❌ Impossible : %d exemplaires sont empruntés.\n", empruntes);
            printf("   Le minimum autorisé est %d.\n", empruntes);
        }
    } while (nouveau_nb < empruntes);
    
    T_Nbr_exemplaires[index] = nouveau_nb;
    printf("\n✅ Nombre d'exemplaires modifié avec succès !\n");
    pause();
}

void rechercher_livre() {
    clear_screen();
    printf("\n╔══════════════════════════════════════════════════════════════════╗\n");
    printf("║           🔍 RECHERCHER UN LIVRE                                 ║\n");
    printf("╚══════════════════════════════════════════════════════════════════╝\n\n");
    
    printf("1. Rechercher par numéro\n");
    printf("2. Rechercher par titre\n");
    int choix = saisir_entier("\nVotre choix : ");
    
    if (choix == 1) {
        int n_livre = saisir_entier("\n📖 Numéro du livre : ");
        int index = trouver_livre_par_numero(n_livre);
        
        if (index == -1) {
            printf("\n❌ Aucun livre trouvé avec ce numéro.\n");
        } else {
            int empruntes = compter_exemplaires_empruntes(n_livre);
            printf("\n✅ Livre trouvé :\n");
            printf("┌─────────┬──────────────────────────────────────────┬─────────────┬──────────────┐\n");
            printf("│ N°Livre │ Titre                                    │ Exemplaires │ Disponibles  │\n");
            printf("├─────────┼──────────────────────────────────────────┼─────────────┼──────────────┤\n");
            printf("│ %-7d │ %-40s │ %-11d │ %-12d │\n", 
                   T_NLivre[index], T_Titre[index], T_Nbr_exemplaires[index],
                   T_Nbr_exemplaires[index] - empruntes);
            printf("└─────────┴──────────────────────────────────────────┴─────────────┴──────────────┘\n");
        }
    } else if (choix == 2) {
        char recherche[50];
        printf("\n📝 Titre (ou partie du titre) : ");
        vider_buffer();
        fgets(recherche, 50, stdin);
        recherche[strcspn(recherche, "\n")] = 0;
        
        int trouve = 0;
        printf("\n✅ Résultats de la recherche :\n");
        printf("┌─────────┬──────────────────────────────────────────┬─────────────┬──────────────┐\n");
        printf("│ N°Livre │ Titre                                    │ Exemplaires │ Disponibles  │\n");
        printf("├─────────┼──────────────────────────────────────────┼─────────────┼──────────────┤\n");
        
        for (int i = 0; i < nb_livres; i++) {
            if (strstr(T_Titre[i], recherche) != NULL) {
                int empruntes = compter_exemplaires_empruntes(T_NLivre[i]);
                printf("│ %-7d │ %-40s │ %-11d │ %-12d │\n", 
                       T_NLivre[i], T_Titre[i], T_Nbr_exemplaires[i],
                       T_Nbr_exemplaires[i] - empruntes);
                trouve = 1;
            }
        }
        
        printf("└─────────┴──────────────────────────────────────────┴─────────────┴──────────────┘\n");
        
        if (!trouve) {
            printf("\n❌ Aucun livre trouvé correspondant à '%s'.\n", recherche);
        }
    } else {
        printf("\n❌ Choix invalide.\n");
    }
    
    pause();
}

void afficher_livres_disponibles() {
    clear_screen();
    printf("\n╔══════════════════════════════════════════════════════════════════╗\n");
    printf("║           📗 LIVRES DISPONIBLES À L'EMPRUNT                      ║\n");
    printf("╚══════════════════════════════════════════════════════════════════╝\n\n");
    
    int count = 0;
    printf("┌─────────┬──────────────────────────────────────────┬──────────────┐\n");
    printf("│ N°Livre │ Titre                                    │ Disponibles  │\n");
    printf("├─────────┼──────────────────────────────────────────┼──────────────┤\n");
    
    for (int i = 0; i < nb_livres; i++) {
        int empruntes = compter_exemplaires_empruntes(T_NLivre[i]);
        int disponibles = T_Nbr_exemplaires[i] - empruntes;
        
        if (disponibles > 0) {
            printf("│ %-7d │ %-40s │ %-12d │\n", 
                   T_NLivre[i], T_Titre[i], disponibles);
            count++;
        }
    }
    
    printf("└─────────┴──────────────────────────────────────────┴──────────────┘\n");
    
    if (count == 0) {
        printf("\n❌ Aucun livre disponible actuellement.\n");
    } else {
        printf("\n📊 Total : %d livre(s) disponible(s)\n", count);
    }
    
    pause();
}

void menu_bibliotheque() {
    int choix;
    
    do {
        clear_screen();
        printf("\n╔══════════════════════════════════════════════════════════════════╗\n");
        printf("║              📚 GESTION DE LA BIBLIOTHÈQUE                       ║\n");
        printf("╚══════════════════════════════════════════════════════════════════╝\n\n");
        
        printf("  1️⃣  Afficher tous les livres\n");
        printf("  2️⃣  Ajouter un nouveau livre\n");
        printf("  3️⃣  Supprimer un livre\n");
        printf("  4️⃣  Modifier le nombre d'exemplaires\n");
        printf("  5️⃣  Rechercher un livre\n");
        printf("  6️⃣  Afficher les livres disponibles\n");
        printf("  0️⃣  Retour au menu principal\n");
        
        printf("\n┌─────────────────────────────────────────┐\n");
        choix = saisir_entier("│ Votre choix : ");
        printf("└─────────────────────────────────────────┘\n");
        
        switch(choix) {
            case 1: afficher_tous_livres(); break;
            case 2: ajouter_livre(); break;
            case 3: supprimer_livre(); break;
            case 4: modifier_exemplaires(); break;
            case 5: rechercher_livre(); break;
            case 6: afficher_livres_disponibles(); break;
            case 0: printf("\n↩️  Retour au menu principal...\n"); break;
            default: 
                printf("\n❌ Choix invalide !\n");
                pause();
        }
    } while(choix != 0);
}