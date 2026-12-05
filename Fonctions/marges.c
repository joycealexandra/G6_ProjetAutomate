#include "../G6_graphe.h"

#define PAS_D_ARC -999999

void marges(Graphe* G)
{
    int n = G->nb_taches + 2;

    printf("\n* Calcul des marges\n");

    // Parcours de tous les sommets
    for (int i = 0; i < n; i++)
    {
        // Calcul de la marge totale
        G->marge_totale[i] = G->date_tard[i] - G->date_tot[i];

        printf("\nSommet %d :\n", i);

        printf("Marge totale : %d - %d = %d\n",
               G->date_tard[i], G->date_tot[i],
               G->marge_totale[i]);

        int min = -1;

        // Recherche des successeurs du sommet i
        for (int j = 0; j < n; j++)
        {
            if (G->matrice[i][j] != PAS_D_ARC)
            {
                // Calcul de la marge pour chaque successeur
                int marge = G->date_tot[j] - G->date_tot[i]
                            - G->duree[i];

                printf("Successeur %d : %d - %d - %d = %d\n",
                       j, G->date_tot[j], G->date_tot[i],
                       G->duree[i], marge);

                // On conserve la plus petite marge
                if (min == -1 || marge < min)
                {
                    min = marge;
                }
            }
        }

        // Cas du sommet final sans successeur
        if (min == -1)
        {
            min = 0;
        }

        // Stockage de la marge libre
        G->marge_libre[i] = min;

        printf("Marge libre : %d\n", G->marge_libre[i]);
    }

    // Affichage du tableau recapitulatif
    printf("\n* Tableau des marges\n");

    printf("%-10s %-15s %-15s\n",
           "Sommet", "Marge totale", "Marge libre");

    for (int i = 0; i < n; i++)
    {
        printf("%-10d %-15d %-15d\n",
               i, G->marge_totale[i], G->marge_libre[i]);
    }
}