
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Nombre maximal de sommets
#define MAX 100

int calculerRangs(int matrice[MAX][MAX], int n, int rang[MAX])
{
    // Tous les rangs sont inconnus au depart
    for (int i = 0; i < n; i++)
    {
        rang[i] = -1;
    }

    int niveau = 0;
    int restant = n;

    // Tant qu'il reste des sommets a traiter
    while (restant > 0)
    {
        // Tableau des points d'entree
        int entrees[MAX];

        // Nombre de points d'entree trouves
        int nbEntrees = 0;

        // Parcourir tous les sommets
        for (int j = 0; j < n; j++)
        {
            // Si le sommet n'a pas encore de rang
            if (rang[j] == -1)
            {
                bool pred = false;

                // Rechercher ses predecesseurs
                for (int i = 0; i < n; i++)
                {
                    if (matrice[i][j] != -1 && rang[i] == -1)
                    {
                        pred = true;
                        break;
                    }
                }

                // Ajouter les sommets sans predecesseur
                if (pred == false)
                {
                    entrees[nbEntrees] = j;
                    nbEntrees++;
                }
            }
        }

        // Si aucun point d'entree, il y a un circuit
        if (nbEntrees == 0)
        {
            printf("Circuit detecte !\n");
            return 0;
        }

        // Donner le meme rang aux points d'entree
        for (int k = 0; k < nbEntrees; k++)
        {
            rang[entrees[k]] = niveau;
            restant--;
        }

        // Passer au rang suivant
        niveau++;
    }

    // Le calcul des rangs a reussi
    return 1;
}

void afficherRangs(int rang[MAX], int n)
{
    // Afficher le rang de chaque sommet
    for (int i = 0; i < n; i++)
    {
        printf("Sommet %d : Rang %d\n", i, rang[i]);
    }
}

int main(void)
{
    char nom[256];
    char ligne[4096];

    // Demander le nom du fichier
    printf("Nom du fichier : ");
    fgets(nom, sizeof(nom), stdin);

    // Supprimer le retour a la ligne
    nom[strcspn(nom, "\n")] = '\0';

    // Ouvrir le fichier en lecture
    FILE *fichier = fopen(nom, "r");

    // Verifier si le fichier existe
    if (fichier == NULL)
    {
        printf("Fichier introuvable !\n");
        return 1;
    }

    // Tableau contenant les taches
    int taches[MAX][MAX];

    // Nombre de valeurs dans chaque ligne
    int nbValeurs[MAX];

    // Nombre de taches
    int N = 0;

    // Lire le fichier ligne par ligne
    while (fgets(ligne, sizeof(ligne), fichier))
    {
        int k = 0;

        // Separer les nombres de la ligne
        char *nombre = strtok(ligne, " \t\r\n");

        // Recuperer les nombres
        while (nombre != NULL)
        {
            // Verifier la taille du tableau
            if (N >= MAX - 2 || k >= MAX)
            {
                printf("Tableau trop grand !\n");
                fclose(fichier);
                return 1;
            }

            // Convertir le texte en entier
            taches[N][k] = atoi(nombre);

            k++;

            // Passer au nombre suivant
            nombre = strtok(NULL, " \t\r\n");
        }

        // Enregistrer uniquement les lignes non vides
        if (k > 0)
        {
            nbValeurs[N] = k;
            N++;
        }
    }

    // Fermer le fichier
    fclose(fichier);

    // Nombre total de sommets avec 0 et N+1
    int n = N + 2;

    // Tableau des durees
    int durees[MAX] = {0};

    // Tableau des rangs
    int rang[MAX];

    // Creation de la matrice
    int matrice[MAX][MAX];

    // -1 signifie absence d'arc
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            matrice[i][j] = -1;
        }
    }

    // Enregistrer les durees
    for (int i = 0; i < N; i++)
    {
        int tache = taches[i][0];

        // Verifier le numero et la duree de la tache
        if (nbValeurs[i] < 2 || tache < 1 || tache > N)
        {
            printf("Tache invalide !\n");
            return 1;
        }

        if (taches[i][1] < 0)
        {
            printf("Duree negative detectee !\n");
            return 1;
        }

        durees[tache] = taches[i][1];
    }

    // Construire les arcs
    for (int i = 0; i < N; i++)
    {
        int j = taches[i][0];

        // Relier les taches sans predecesseur a 0
        if (nbValeurs[i] == 2)
        {
            matrice[0][j] = 0;
        }

        // Relier chaque predecesseur a sa tache
        for (int k = 2; k < nbValeurs[i]; k++)
        {
            int p = taches[i][k];

            // Verifier le numero du predecesseur
            if (p < 1 || p > N)
            {
                printf("Predecesseur invalide !\n");
                return 1;
            }

            matrice[p][j] = durees[p];
        }
    }

    // Ajouter les arcs vers le sommet final
    for (int i = 1; i <= N; i++)
    {
        bool successeur = false;

        // Rechercher les successeurs
        for (int j = 1; j <= N; j++)
        {
            if (matrice[i][j] != -1)
            {
                successeur = true;
                break;
            }
        }

        // Si la tache n'a aucun successeur
        if (successeur == false)
        {
            matrice[i][N + 1] = durees[i];
        }
    }

    // Calculer les rangs
    // Si le calcul reussit, afficher les resultats
    if (calculerRangs(matrice, n, rang) == 1)
    {
        afficherRangs(rang, n);
    }

    return 0;
}
