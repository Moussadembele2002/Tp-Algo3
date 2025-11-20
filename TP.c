#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure pour représenter un étudiant
typedef struct Etudiant {
    char idKairos[20];
    char nom[50];
    char prenom[50];
    float moyenne;
    struct Etudiant* suivant;
} Etudiant;

// Fonction pour créer un nouvel étudiant
Etudiant* creerEtudiant(const char* id, const char* nom, const char* prenom, float moyenne) {
    Etudiant* nouvelEtudiant = (Etudiant*)malloc(sizeof(Etudiant));
    if (nouvelEtudiant == NULL) {
        printf("Erreur d'allocation mémoire\n");
        return NULL;
    }
    
    strcpy(nouvelEtudiant->idKairos, id);
    strcpy(nouvelEtudiant->nom, nom);
    strcpy(nouvelEtudiant->prenom, prenom);
    nouvelEtudiant->moyenne = moyenne;
    nouvelEtudiant->suivant = NULL;
    
    return nouvelEtudiant;
}

// 1. Ajouter un étudiant en tête
void ajouterTete(Etudiant** tete, const char* id, const char* nom, const char* prenom, float moyenne) {
    Etudiant* nouvelEtudiant = creerEtudiant(id, nom, prenom, moyenne);
    if (nouvelEtudiant != NULL) {
        nouvelEtudiant->suivant = *tete;
        *tete = nouvelEtudiant;
        printf("Étudiant ajouté en tête avec succès!\n");
    }
}

// 2. Ajouter un étudiant après un élément donné (par idKairos)
void ajouterApres(Etudiant* tete, const char* idRecherche, const char* id, const char* nom, const char* prenom, float moyenne) {
    Etudiant* courant = tete;
    
    while (courant != NULL) {
        if (strcmp(courant->idKairos, idRecherche) == 0) {
            Etudiant* nouvelEtudiant = creerEtudiant(id, nom, prenom, moyenne);
            if (nouvelEtudiant != NULL) {
                nouvelEtudiant->suivant = courant->suivant;
                courant->suivant = nouvelEtudiant;
                printf("Étudiant ajouté après %s avec succès!\n", idRecherche);
            }
            return;
        }
        courant = courant->suivant;
    }
    printf("Aucun étudiant trouvé avec l'idKairos: %s\n", idRecherche);
}

// 3. Supprimer un étudiant par son idKairos
void supprimerParId(Etudiant** tete, const char* id) {
    Etudiant* courant = *tete;
    Etudiant* precedent = NULL;
    
    // Si la liste est vide
    if (courant == NULL) {
        printf("La liste est vide!\n");
        return;
    }
    
    // Si l'élément à supprimer est en tête
    if (strcmp(courant->idKairos, id) == 0) {
        *tete = courant->suivant;
        free(courant);
        printf("Étudiant avec idKairos %s supprimé avec succès!\n", id);
        return;
    }
    
    // Recherche de l'élément à supprimer
    while (courant != NULL && strcmp(courant->idKairos, id) != 0) {
        precedent = courant;
        courant = courant->suivant;
    }
    
    // Si l'élément n'a pas été trouvé
    if (courant == NULL) {
        printf("Aucun étudiant trouvé avec l'idKairos: %s\n", id);
        return;
    }
    
    // Suppression de l'élément
    precedent->suivant = courant->suivant;
    free(courant);
    printf("Étudiant avec idKairos %s supprimé avec succès!\n", id);
}

// 4. Afficher la liste des étudiants
void afficherListe(Etudiant* tete) {
    if (tete == NULL) {
        printf("La liste est vide!\n");
        return;
    }
    
    printf("\n=== LISTE DES ÉTUDIANTS ===\n");
    Etudiant* courant = tete;
    int compteur = 1;
    
    while (courant != NULL) {
        printf("%d. ID: %s, Nom: %s, Prénom: %s, Moyenne: %.2f\n", 
               compteur, courant->idKairos, courant->nom, courant->prenom, courant->moyenne);
        courant = courant->suivant;
        compteur++;
    }
    printf("===========================\n");
}

// 5. Afficher la moyenne des étudiants de la liste
void afficherMoyenneGenerale(Etudiant* tete) {
    if (tete == NULL) {
        printf("La liste est vide!\n");
        return;
    }
    
    Etudiant* courant = tete;
    float somme = 0;
    int nombreEtudiants = 0;
    
    while (courant != NULL) {
        somme += courant->moyenne;
        nombreEtudiants++;
        courant = courant->suivant;
    }
    
    float moyenneGenerale = somme / nombreEtudiants;
    printf("\nMoyenne générale des %d étudiants: %.2f\n", nombreEtudiants, moyenneGenerale);
}

// 6. Supprimer le dernier élément
void supprimerDernier(Etudiant** tete) {
    if (*tete == NULL) {
        printf("La liste est vide!\n");
        return;
    }
    
    // Si la liste n'a qu'un seul élément
    if ((*tete)->suivant == NULL) {
        free(*tete);
        *tete = NULL;
        printf("Dernier étudiant supprimé avec succès!\n");
        return;
    }
    
    // Recherche de l'avant-dernier élément
    Etudiant* courant = *tete;
    Etudiant* precedent = NULL;
    
    while (courant->suivant != NULL) {
        precedent = courant;
        courant = courant->suivant;
    }
    
    // Suppression du dernier élément
    precedent->suivant = NULL;
    free(courant);
    printf("Dernier étudiant supprimé avec succès!\n");
}

// 7. Vider la liste
void viderListe(Etudiant** tete) {
    Etudiant* courant = *tete;
    Etudiant* suivant;
    
    while (courant != NULL) {
        suivant = courant->suivant;
        free(courant);
        courant = suivant;
    }
    
    *tete = NULL;
    printf("Liste vidée avec succès!\n");
}

// Fonction pour libérer la mémoire avant de quitter
void libererMemoire(Etudiant** tete) {
    viderListe(tete);
}

// Fonction pour afficher le menu
void afficherMenu() {
    printf("\n=== GESTIONNAIRE D'ÉTUDIANTS ===\n");
    printf("1. Ajouter un(e) étudiant(e) en tête\n");
    printf("2. Ajouter un(e) étudiant(e) après un élément donné\n");
    printf("3. Supprimer un(e) étudiant(e) par son idKairos\n");
    printf("4. Afficher la liste des étudiants\n");
    printf("5. Afficher la moyenne des étudiants\n");
    printf("6. Supprimer le dernier élément\n");
    printf("7. Vider la liste\n");
    printf("8. Quitter\n");
    printf("Choix: ");
}

int main() {
    Etudiant* tete = NULL;
    int choix;
    char id[20], nom[50], prenom[50], idRecherche[20];
    float moyenne;
    
    printf("Bienvenue dans le gestionnaire d'étudiants!\n");
    
    do {
        afficherMenu();
        scanf("%d", &choix);
        
        switch (choix) {
            case 1:
                printf("ID Kairos: ");
                scanf("%s", id);
                printf("Nom: ");
                scanf("%s", nom);
                printf("Prénom: ");
                scanf("%s", prenom);
                printf("Moyenne: ");
                scanf("%f", &moyenne);
                ajouterTete(&tete, id, nom, prenom, moyenne);
                break;
                
            case 2:
                if (tete == NULL) {
                    printf("La liste est vide! Ajoutez d'abord un étudiant.\n");
                    break;
                }
                printf("ID Kairos après lequel ajouter: ");
                scanf("%s", idRecherche);
                printf("Nouvel ID Kairos: ");
                scanf("%s", id);
                printf("Nom: ");
                scanf("%s", nom);
                printf("Prénom: ");
                scanf("%s", prenom);
                printf("Moyenne: ");
                scanf("%f", &moyenne);
                ajouterApres(tete, idRecherche, id, nom, prenom, moyenne);
                break;
                
            case 3:
                if (tete == NULL) {
                    printf("La liste est vide!\n");
                    break;
                }
                printf("ID Kairos à supprimer: ");
                scanf("%s", id);
                supprimerParId(&tete, id);
                break;
                
            case 4:
                afficherListe(tete);
                break;
                
            case 5:
                afficherMoyenneGenerale(tete);
                break;
                
            case 6:
                supprimerDernier(&tete);
                break;
                
            case 7:
                viderListe(&tete);
                break;
                
            case 8:
                printf("Au revoir!\n");
                break;
                
            default:
                printf("Choix invalide! Veuillez choisir entre 1 et 8.\n");
        }
        
    } while (choix != 8);
    
    // Libération de la mémoire avant de quitter
    libererMemoire(&tete);
    
    return 0;
}