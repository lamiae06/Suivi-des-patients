#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Patient {
    int numero;
    char nom[40];
    int priorite;
} Patient;

typedef struct Cellule {
    Patient info;
    struct Cellule* prec;
    struct Cellule* suiv;
} Cellule;

typedef struct {
    Cellule* tete;
    Cellule* queue;
} ListeD;

typedef struct Noeud {
    int numero;
    struct Noeud* suiv;
} Noeud;

typedef struct {
    Noeud* tete;
    Noeud* queue;
} File;

void initialiserlist(ListeD* l) {
    l->tete = l->queue = NULL;
}

ListeD* insererfin(ListeD* l, int n, char nom[], int p) {
    Cellule* ne = (Cellule*)malloc(sizeof(Cellule));

    if (ne == NULL) {
        exit(-1);
    }

    ne->info.numero = n;
    strcpy(ne->info.nom, nom);
    ne->info.priorite = p;
    ne->suiv = NULL;

    if (l->queue == NULL) {
        ne->prec = NULL;
        l->tete = ne;
        l->queue = ne;
    }
    else {
        ne->prec = l->queue;
        l->queue->suiv = ne;
        l->queue = ne;
    }

    return l;
}

int recherchePatient(ListeD* l, int numero) {
    if (l == NULL || l->tete == NULL) {
        return 0;
    }

    Cellule* curr = l->tete;

    while (curr != NULL) {
        if (curr->info.numero == numero) {
            return 1;
        }
        curr = curr->suiv;
    }

    return 0;
}

ListeD* supprimer(ListeD* l, int n) {
    if (l == NULL || l->tete == NULL) {
        return l;
    }

    if (l->tete->info.numero == n) {
        Cellule* supp = l->tete;
        l->tete = supp->suiv;

        if (l->tete == NULL) {
            l->queue = NULL;
        }
        else {
            l->tete->prec = NULL;
        }

        free(supp);
        return l;
    }

    if (l->queue->info.numero == n) {
        Cellule* supp = l->queue;
        l->queue = supp->prec;
        l->queue->suiv = NULL;

        free(supp);
        return l;
    }

    Cellule* curr = l->tete;

    while (curr != NULL) {
        if (curr->info.numero == n) {
            curr->prec->suiv = curr->suiv;
            curr->suiv->prec = curr->prec;

            free(curr);
            return l;
        }

        curr = curr->suiv;
    }

    return l;
}

void afficherListe(ListeD* l) {
    Cellule* curr = l->tete;

    printf("\n");
    printf("================================================\n");
    printf("              LISTE DES PATIENTS                \n");
    printf("================================================\n");
    printf("%-12s %-25s %-10s\n", "NUMERO", "NOM", "PRIORITE");
    printf("------------------------------------------------\n");

    if (curr == NULL) {
        printf("          Aucun patient disponible.\n");
    }

    while (curr != NULL) {
        printf("%-12d %-25s %-10d\n",
            curr->info.numero,
            curr->info.nom,
            curr->info.priorite);

        curr = curr->suiv;
    }

    printf("================================================\n");
}

void afficherInverse(ListeD* l) {
    Cellule* curr = l->queue;

    printf("\n========== PARCOURS INVERSE ==========\n");

    while (curr != NULL) {
        printf("%d - %s - Priorite : %d\n",
            curr->info.numero,
            curr->info.nom,
            curr->info.priorite);

        curr = curr->prec;
    }
}

void libererListe(ListeD* l) {
    Cellule* supp;

    while (l->tete != NULL) {
        supp = l->tete;
        l->tete = supp->suiv;
        free(supp);
    }

    l->queue = NULL;
}

void fileinit(File* f) {
    f->queue = f->tete = NULL;
}

File* enfiler(File* f, int n) {
    Noeud* ne = (Noeud*)malloc(sizeof(Noeud));

    if (ne == NULL) {
        exit(-1);
    }

    ne->numero = n;
    ne->suiv = NULL;

    if (f->tete == NULL) {
        f->queue = f->tete = ne;
    }
    else {
        f->queue->suiv = ne;
        f->queue = ne;
    }

    return f;
}

File* defiler(File* f, int* n) {
    if (f == NULL || f->tete == NULL) {
        return f;
    }

    *n = f->tete->numero;

    Noeud* supp = f->tete;
    f->tete = supp->suiv;

    if (f->tete == NULL) {
        f->queue = NULL;
    }

    free(supp);

    return f;
}

void afficherFile(File* f) {
    Noeud* curr = f->tete;

    printf("\n========== FILE D'ATTENTE ==========\n");

    if (curr == NULL) {
        printf("File vide.\n");
    }

    while (curr != NULL) {
        printf("[%d] ", curr->numero);
        curr = curr->suiv;
    }

    printf("\n");
}

void libererFile(File* f) {
    int n;

    while (f->tete != NULL) {
        defiler(f, &n);
    }
}

void triSelection(Patient T[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min = i;

        for (int j = i + 1; j < n; j++) {
            if (T[j].priorite < T[min].priorite) {
                min = j;
            }
        }

        Patient temp = T[i];
        T[i] = T[min];
        T[min] = temp;
    }
}

void triBulles(Patient T[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (T[j].numero > T[j + 1].numero) {
                Patient temp = T[j];
                T[j] = T[j + 1];
                T[j + 1] = temp;
            }
        }
    }
}

void afficherTableau(Patient T[], int n) {
    printf("\n");
    printf("================================================\n");
    printf("%-12s %-25s %-10s\n", "NUMERO", "NOM", "PRIORITE");
    printf("------------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        printf("%-12d %-25s %-10d\n",
            T[i].numero,
            T[i].nom,
            T[i].priorite);
    }

    printf("================================================\n");
}

int main() {
    ListeD l;
    File f;
    int numero;

    initialiserlist(&l);
    fileinit(&f);

    printf("\n");
    printf("********************************************\n");
    printf("          CENTRE MEDICAL - GESTION          \n");
    printf("********************************************\n");

    printf("\n========== INSERTION DES PATIENTS ==========\n");

    insererfin(&l, 101, "Amine", 3);
    insererfin(&l, 102, "Sara", 1);
    insererfin(&l, 103, "Youssef", 2);
    insererfin(&l, 104, "Salma", 4);

    afficherListe(&l);

    afficherInverse(&l);

    printf("\n========== RECHERCHE D'UN PATIENT ==========\n");

    numero = 102;

    if (recherchePatient(&l, numero)) {
        printf("[OK] Patient %d trouve.\n", numero);
    }
    else {
        printf("[X] Patient %d introuvable.\n", numero);
    }

    numero = 110;

    if (recherchePatient(&l, numero)) {
        printf("[OK] Patient %d trouve.\n", numero);
    }
    else {
        printf("[X] Patient %d introuvable.\n", numero);
    }

    printf("\n========== SUPPRESSION D'UN PATIENT ==========\n");

    supprimer(&l, 103);

    printf("[OK] Suppression du patient 103.\n");

    afficherListe(&l);

    printf("\n========== GESTION DE LA FILE ==========\n");

    enfiler(&f, 101);
    enfiler(&f, 102);
    enfiler(&f, 103);

    afficherFile(&f);

    if (f.tete != NULL) {
        defiler(&f, &numero);
        printf("[OK] Patient %d pris en charge.\n", numero);
    }

    if (f.tete != NULL) {
        defiler(&f, &numero);
        printf("[OK] Patient %d pris en charge.\n", numero);
    }

    afficherFile(&f);

    printf("\n========== TRI PAR SELECTION ==========\n");

    Patient T1[] = {
        {101, "Amine", 3},
        {102, "Sara", 1},
        {103, "Youssef", 2},
        {104, "Salma", 4}
    };

    int taille = sizeof(T1) / sizeof(T1[0]);

    printf("\nAvant le tri :\n");
    afficherTableau(T1, taille);

    triSelection(T1, taille);

    printf("\nApres le tri par priorite croissante :\n");
    afficherTableau(T1, taille);

    printf("\n========== TRI A BULLES ==========\n");

    Patient T2[] = {
        {104, "Salma", 4},
        {102, "Sara", 1},
        {101, "Amine", 3},
        {103, "Youssef", 2}
    };

    printf("\nAvant le tri :\n");
    afficherTableau(T2, taille);

    triBulles(T2, taille);

    printf("\nApres le tri par numero croissant :\n");
    afficherTableau(T2, taille);

    libererListe(&l);
    libererFile(&f);

    printf("\n[OK] Memoire liberee.\n");
    printf("********************************************\n");
    printf("              FIN DU PROGRAMME              \n");
    printf("********************************************\n");

    return 0;
}
