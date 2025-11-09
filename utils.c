#include <stdio.h>
#include <stdlib.h>
#include "utils.h"

void clear_screen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void pause() {
    printf("\n┌─────────────────────────────────────────┐\n");
    printf("│  Appuyez sur Entrée pour continuer...  │\n");
    printf("└─────────────────────────────────────────┘\n");
    vider_buffer();
    getchar();
}

int saisir_entier(const char *message) {
    int valeur;
    int resultat;
    
    do {
        printf("%s", message);
        resultat = scanf("%d", &valeur);
        vider_buffer();
        
        if (resultat != 1) {
            printf("❌ Erreur : veuillez entrer un nombre entier valide.\n");
        }
    } while (resultat != 1);
    
    return valeur;
}

void vider_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int est_bissextile(int annee) {
    return (annee % 4 == 0 && annee % 100 != 0) || (annee % 400 == 0);
}

int jours_dans_mois(int mois, int annee) {
    int jours[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    
    if (mois == 2 && est_bissextile(annee)) {
        return 29;
    }
    
    return jours[mois - 1];
}

int date_valide(int jour, int mois, int annee) {
    // Vérification de base
    if (annee < 1900 || annee > 2100) return 0;
    if (mois < 1 || mois > 12) return 0;
    if (jour < 1) return 0;
    
    // Vérification du jour selon le mois
    if (jour > jours_dans_mois(mois, annee)) return 0;
    
    return 1;
}

int comparer_dates(int j1, int m1, int a1, int j2, int m2, int a2) {
    // Comparer les années
    if (a1 < a2) return -1;
    if (a1 > a2) return 1;
    
    // Années égales, comparer les mois
    if (m1 < m2) return -1;
    if (m1 > m2) return 1;
    
    // Mois égaux, comparer les jours
    if (j1 < j2) return -1;
    if (j1 > j2) return 1;
    
    // Dates identiques
    return 0;
}

void ajouter_mois(int *j, int *m, int *a) {
    int jour = *j;
    int mois = *m;
    int annee = *a;
    
    // Incrémenter le mois
    mois++;
    
    // Si on dépasse décembre, passer à l'année suivante
    if (mois > 12) {
        mois = 1;
        annee++;
    }
    
    // Ajuster le jour si nécessaire (ex: 31 janvier + 1 mois = 28/29 février)
    int max_jours = jours_dans_mois(mois, annee);
    if (jour > max_jours) {
        jour = max_jours;
    }
    
    *j = jour;
    *m = mois;
    *a = annee;
}

void afficher_date(int jour, int mois, int annee) {
    printf("%02d/%02d/%04d", jour, mois, annee);
}