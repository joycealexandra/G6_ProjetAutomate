#include "G6_graphe.h"
//
// Created by HP on 20/11/2026.
//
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
            G ->matrice[i][j]= 0;
        }
    }
}

int charger_graphe(const char *f, Graphe* G)
{

}

void afficher_triplets(const Graphe* G)
{

}