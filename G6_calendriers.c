
#include <stdio.h>
#include "G6_graphe.h"

#define PAS_D_ARC -999999

// Calcul du calendrier au plus tot
void calendrier_tot(Graphe* G)
{
    int nb_sommets = G->nb_taches + 2;
    int fin = G->nb_taches + 1;
    int rang_max = G->rang[fin];
    int calcul;

    // Initialisation des dates au plus tot
    for (int i = 0; i < nb_sommets; i++)
    {
        G->date_tot[i] = 0;
    }

    printf("\n* Calcul du calendrier au plus tot\n");
    printf("Sommet 0 : date au plus tot = 0\n");

    // Parcours des rangs dans l'ordre croissant
    for (int r = 1; r <= rang_max; r++)
    {
        for (int j = 0; j < nb_sommets; j++)
        {
            if (G->rang[j] == r)
            {
                // Recherche des predecesseurs
                for (int i = 0; i < nb_sommets; i++)
                {
                    if (G->matrice[i][j] != PAS_D_ARC)
                    {
                        calcul = G->date_tot[i]
                                 + G->matrice[i][j];

                        printf("Arc %d -> %d : %d + %d = %d\n",
                               i, j, G->date_tot[i],
                               G->matrice[i][j], calcul);

                        // Conservation de la valeur maximale
                        if (calcul > G->date_tot[j])
                        {
                            G->date_tot[j] = calcul;
                        }
                    }
                }

                printf("Sommet %d : date au plus tot = %d\n",
                       j, G->date_tot[j]);
            }
        }
    }

    // Affichage de la duree totale du projet
    printf("\nDuree totale du projet : %d\n",
           G->date_tot[fin]);
}


// Calcul du calendrier au plus tard
void calendrier_tard(Graphe* G)
{
    int nb_sommets = G->nb_taches + 2;
    int fin = G->nb_taches + 1;
    int rang_max = G->rang[fin];
    int calcul;

    // Initialisation des dates au plus tard
    for (int i = 0; i < nb_sommets; i++)
    {
        G->date_tard[i] = G->date_tot[fin];
    }

    printf("\n* Calcul du calendrier au plus tard\n");

    // La date au plus tard de fin est egale
    // a sa date au plus tot
    printf("Sommet %d : date au plus tard = %d\n",
           fin, G->date_tard[fin]);

    // Parcours des rangs dans l'ordre decroissant
    for (int r = rang_max - 1; r >= 0; r--)
    {
        for (int i = 0; i < nb_sommets; i++)
        {
            if (G->rang[i] == r)
            {
                // Recherche des successeurs
                for (int j = 0; j < nb_sommets; j++)
                {
                    if (G->matrice[i][j] != PAS_D_ARC)
                    {
                        calcul = G->date_tard[j]
                                 - G->matrice[i][j];

                        printf("Arc %d -> %d : %d - %d = %d\n",
                               i, j, G->date_tard[j],
                               G->matrice[i][j], calcul);

                        // Conservation de la valeur minimale
                        if (calcul < G->date_tard[i])
                        {
                            G->date_tard[i] = calcul;
                        }
                    }
                }

                printf("Sommet %d : date au plus tard = %d\n",
                       i, G->date_tard[i]);
            }
        }
    }

    // Affichage du tableau recapitulatif
    printf("\n* Tableau des calendriers\n");

    printf("%-10s %-10s %-15s %-15s\n",
           "Sommet", "Rang", "Au plus tot", "Au plus tard");

    for (int i = 0; i < nb_sommets; i++)
    {
        printf("%-10d %-10d %-15d %-15d\n",
               i, G->rang[i],
               G->date_tot[i], G->date_tard[i]);
    }
}
