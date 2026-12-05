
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

