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
 int n = G->nb_taches + 2; 
    int i, j, nb_arcs = 0;

    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            if (G->matrice[i][j] != PAS_D_ARC)
                nb_arcs++;

    printf("* Création du graphe d'ordonnancement :\n");
    printf("%d sommets\n", n);
    printf("%d arcs\n", nb_arcs);
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            if (G->matrice[i][j] != PAS_D_ARC)
                printf("%d -> %d = %d\n", i, j, G->matrice[i][j]);
}


int verifier_sommets_entree(const Graphe* G)
{
    int nb_sommets = G->nb_taches + 2;


    int nb_entrees = 0;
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
    return nb_entrees;
}
  int verifier_sorties(const Graphe* G){
    int nb_sommets = G->nb_taches + 2,nb_sorties=0;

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
   return nb_sorties;
}



int verifier_circuit(const Graphe* G){
        int nb_sommets = G->nb_taches + 2;
        int deg_entrant[max_sommets] = {0};
        int supprime[max_sommets] = {0};
        int nb_supprimes = 0;

        // Calcul du degre entrant initial de chaque sommet j
        for (int i = 0; i < nb_sommets; i++)
        {
            for (int j = 0; j < nb_sommets; j++)
            {
                if (G->matrice[i][j] != PAS_D_ARC)
                {
                    deg_entrant[j]++;
                }
            }
        }

        while (nb_supprimes < nb_sommets)
        {
            int entrees[max_sommets];
            int nb_entrees_tour = 0;

            for (int j = 0; j < nb_sommets; j++)
            {
                if (supprime[j] == 0 && deg_entrant[j] == 0)
                {
                    entrees[nb_entrees_tour] = j;
                    nb_entrees_tour++;
                }
            }

            if (nb_entrees_tour == 0)
            {
                return 0; // Circuit detecte
            }

            for (int i = 0; i < nb_entrees_tour; i++)
            {
                int u = entrees[i];
                supprime[u] = 1;
                nb_supprimes++;

                for (int v = 0; v < nb_sommets; v++)
                {
                    if (G->matrice[u][v] != PAS_D_ARC)
                    {
                        deg_entrant[v]--;
                    }
                }
            }
        }

        return 1;
    }


int verifier_arc_negatifs(const Graphe* G){
    int sommets = G->nb_taches + 2;
    for (int i = 0; i < sommets; i++)
    {
        for (int j = 0; j < sommets; j++)
        {
            if (G->matrice[i][j] != PAS_D_ARC && G->matrice[i][j] < 0)
            {
                return 0;
            }
        }
    }


    return 1;

}

int verifier_ordonnancement(const Graphe* G)
{
    if (verifier_sommets_entree(G)== 1 &&
        verifier_sorties(G) == 1 &&
        verifier_circuit(G) == 1 &&
        verifier_arc_negatifs(G) == 1)
    {
        return 1;
    }
    return 0;
}

static void parcourir_chemins_critiques(const Graphe *G, int sommet,int fin, int chemin[], int indice)
{
    chemin[indice] = sommet;

    if (sommet == fin) {
        printf("%d", chemin[0]);
        for (int i = 1; i <= indice; i++) {
            printf(" -> %d", chemin[i]);
        }
        printf("\n");
        return;
    }

    for (int suivant = 1; suivant <= fin; suivant++) {
        int poids = G->matrice[sommet][suivant];

        // On suit uniquement les arcs serres entre deux sommets critiques.
        if (poids != PAS_D_ARC
            && G->marge_totale[sommet] == 0
            && G->marge_totale[suivant] == 0
            && (long long) G->date_tot[sommet] + poids == G->date_tot[suivant]) {
            parcourir_chemins_critiques(G, suivant, fin, chemin, indice + 1);
            }
    }
}

void afficher_chemin_critique(const Graphe *G)
{
    int chemin[max_sommets];
    int fin = G->nb_taches + 1;

    printf("Chemin(s) critique(s) :\n");
    parcourir_chemins_critiques(G, 0, fin, chemin, 0);
}
