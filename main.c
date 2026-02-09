#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * PROJET #3 RAFFINÉ : GESTIONNAIRE DE NOTES INTERACTIF
 * -----------------------------------------------------
 * Fonctionnalités : Tri, Ajout dynamique et Feedback automatique.
 */

typedef struct {
    char nom[50];
    float note;
} Etudiant;

// Fonction pour vider le tampon d'entrée
void viderTampon() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// --- FONCTIONS DE TRI (TRI À BULLES) ---

void trierParNom(Etudiant liste[], int n) {
    Etudiant temp;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (strcmp(liste[j].nom, liste[j+1].nom) > 0) {
                temp = liste[j];
                liste[j] = liste[j+1];
                liste[j+1] = temp;
            }
        }
    }
    printf(" Liste triee par ordre alphabetique.\n");
}

void trierParNote(Etudiant liste[], int n, int croissant) {
    Etudiant temp;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            int cond = croissant ? (liste[j].note > liste[j+1].note) : (liste[j].note < liste[j+1].note);
            if (cond) {
                temp = liste[j];
                liste[j] = liste[j+1];
                liste[j+1] = temp;
            }
        }
    }
    printf(" Liste triee par mérite.\n");
}

// --- NOUVELLE FONCTION : AJOUTER UN ETUDIANT ---

void ajouterEtudiant(Etudiant liste[], int *n) {
    if (*n >= 100) {
        printf(" Erreur : La classe est complète (max 100).\n");
        return;
    }

    FILE *fichier = fopen("students.txt", "a");
    if (fichier == NULL) {
        printf(" Erreur d'ouverture du fichier.\n");
        return;
    }

    Etudiant nouvel;
    printf("\n--- Ajouter un nouvel etudiant ---\n");
    printf("Nom de l'etudiant : ");
    viderTampon();
    fgets(nouvel.nom, 50, stdin);
    nouvel.nom[strcspn(nouvel.nom, "\n")] = 0;

    do {
        printf("Note (0 a 20) : ");
        scanf("%f", &nouvel.note);
        if (nouvel.note < 0 || nouvel.note > 20) printf(" Note invalide ! Tapez entre 0 et 20.\n");
    } while (nouvel.note < 0 || nouvel.note > 20);

    // Enregistrement dans le fichier
    fprintf(fichier, "%s;%.2f\n", nouvel.nom, nouvel.note);
    fclose(fichier);

    // Ajout dans la liste en mémoire (pour éviter de recharger le fichier)
    liste[*n] = nouvel;
    (*n)++;

    printf(" Etudiant '%s' ajoute avec succes !\n", nouvel.nom);
}

// Fonction d'affichage avec Feedback (Admis/Ajourné)
void afficherListe(Etudiant liste[], int n) {
    printf("\n%-15s | %-6s | %s\n", "Etudiant", "Note", "Feedback");
    printf("-------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        char *feedback = (liste[i].note >= 10) ? "Admis" : "Ajourne";
        printf("%-15s | %-6.2f | %s\n", liste[i].nom, liste[i].note, feedback);
    }
}

int main() {
    Etudiant classe[100];
    int n = 0;
    char ligne[100];

    // Chargement initial
    FILE *fichier = fopen("students.txt", "r");
    if (fichier != NULL) {
        while (fgets(ligne, sizeof(ligne), fichier) && n < 100) {
            if (sscanf(ligne, "%[^;];%f", classe[n].nom, &classe[n].note) == 2) {
                n++;
            }
        }
        fclose(fichier);
    }

    int choix;
    do {
        printf("\n=== MENU GESTIONNAIRE DE NOTES ===\n");
        printf("1. Voir la liste et feedbacks\n");
        printf("2. Ajouter un etudiant\n");
        printf("3. Trier par ordre alphabetique\n");
        printf("4. Trier par merite (Max -> Min)\n");
        printf("5. Quitter\n");
        printf("Choix : ");
        scanf("%d", &choix);

        switch (choix) {
            case 1: afficherListe(classe, n); break;
            case 2: ajouterEtudiant(classe, &n); break;
            case 3: trierParNom(classe, n); afficherListe(classe, n); break;
            case 4: trierParNote(classe, n, 0); afficherListe(classe, n); break;
            case 5: printf("Fermeture...\n"); break;
            default: printf("Choix inconnu.\n");
        }
    } while (choix != 5);

    return 0;
}
