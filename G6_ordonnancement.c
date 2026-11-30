#include "G6_graphe.h"
#include <math.h>
//
// Created by HP on 20/11/2026.
//
#define PAS_D_ARC -999999
void initialiser_graphe(Graphe* G)
{
G ->nb_taches = 0;
    for (int i = 0; i < max_sommets; i++)
    {
        G -> duree[i]= 0;
        G ->rang[i]=-1;
        G -> date_tot[i]= 0;
        G ->date_tard[i]= 0;
        G ->marge_libre[i]= 0;
        G->marge_totale[i] = 0;
    }
    for (int i = 0; i < max_sommets; i++)
    {
        for (int j = 0; j < max_sommets; j++)
        {
            G ->matrice[i][j]= PAS_D_ARC;
        }
    }
}

int charger_graphe(const char *f, Graphe* G)
{

}

void afficher_triplets(const Graphe* G)
{

}

int verifier_ordonnancement(const Graphe* G)
{
    int nb_sommets = G->nb_taches + 2;
    int deg_entrant[max_sommets] = {0};
    int supprime[max_sommets] = {0};
    int nb_supprimes = 0;

    int nb_entrees = 0,nb_sorties=0;
    for (int j = 0; j < nb_sommets; j++)
    {
        int nb_pred = 0;
        for (int k = 0; k < nb_sommets; k++)
        {
            if (G->matrice[k][j] != PAS_D_ARC)
                nb_pred++;
        }
        if (nb_pred == 0)
        {
            nb_entrees++;

        }
    }

    if (nb_entrees == 1)
        printf("Il y a un seul point d'entree, \n");
    else
    {
        printf("Erreur : il y a %d point(s) d'entree\n", nb_entrees);
        return 0;
    }
    for (int k = 0; k < nb_sommets; k++)
    {
        int nb_suc = 0;
        for (int j = 0; j < nb_sommets; j++)
        {
            if (G->matrice[k][j] != PAS_D_ARC)
            {
                nb_suc++;
            }
        }
        if (nb_suc == 0)
            nb_sorties++;

    }
    if (nb_sorties == 1)
        printf("il y'a une seule sortie\n");
    else
    {
        printf("Erreur : il y a %d sortie\n", nb_sorties);
        return 0;
    }
    }

