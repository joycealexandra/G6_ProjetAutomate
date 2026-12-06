#include "G6_graphe.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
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
   FILE *fichier = fopen(f, "r");
    char ligne[1000];
    int valeurs[max_sommets + 2];
    int est_pred[max_sommets][max_sommets] = {{0}};
    int definie[max_sommets] = {0};
    int a_successeur[max_sommets] = {0};
    int num_ligne = 0, nb, lu, x, t, p, k, N, omega;
    char *curseur;

    if (fichier == NULL)
        return 0;

    initialiser_graphe(G);


    while (fgets(ligne, sizeof(ligne), fichier) != NULL)
    {
        num_ligne++;

        nb = 0;
        curseur = ligne;
        while (sscanf(curseur, "%d%n", &x, &lu) == 1)
        {
            if (nb >= max_sommets + 2)
            {
                printf("ERREUR ligne %d : trop de valeurs\n", num_ligne);
                fclose(fichier);
                return 0;
            }
            valeurs[nb++] = x;
            curseur += lu;
        }

        while (*curseur == ' ' || *curseur == '\t' || *curseur == '\r' || *curseur == '\n')
            curseur++;
        if (*curseur != '\0')
        {
            printf("ERREUR ligne %d : valeur non entière -> %s\n", num_ligne, ligne);
            fclose(fichier);
            return 0;
        }

        if (nb == 0)
            continue;
        if (nb < 2)
        {
            printf("ERREUR ligne %d : il faut un numéro de tâche et une durée\n", num_ligne);
            fclose(fichier);
            return 0;
        }

        t = valeurs[0];
        if (t < 1 || t > max_sommets - 2)
        {
            printf("ERREUR ligne %d : numéro de tâche %d invalide (de 1 à %d)\n",
                   num_ligne, t, max_sommets - 2);
            fclose(fichier);
            return 0;
        }
        if (definie[t])
        {
            printf("ERREUR ligne %d : la tâche %d est définie deux fois\n", num_ligne, t);
            fclose(fichier);
            return 0;
        }
        definie[t] = 1;
        G->duree[t] = valeurs[1];
        G->nb_taches++;

        for (k = 2; k < nb; k++)
        {
            p = valeurs[k];
            if (p < 1 || p > max_sommets - 2)
            {
                printf("ERREUR ligne %d : prédécesseur %d invalide\n", num_ligne, p);
                fclose(fichier);
                return 0;
            }
            est_pred[p][t] = 1;
        }
    }
    fclose(fichier);

    N = G->nb_taches;
    for (t = 1; t <= N; t++)
        if (!definie[t])
        {
            printf("ERREUR : il manque la tâche %d (les tâches vont de 1 à N)\n", t);
            return 0;
        }
    for (p = 1; p < max_sommets; p++)
        for (t = 1; t < max_sommets; t++)
            if (est_pred[p][t] && (p > N || t > N))
            {
                printf("ERREUR : la tâche %d a pour prédécesseur %d, qui n'existe pas\n", t, p);
                return 0;
            }

    // Construction de la matrice des valeurs
    omega = N + 1;
    for (t = 1; t <= N; t++)
        for (p = 1; p <= N; p++)
            if (est_pred[p][t])
            {
                G->matrice[p][t] = G->duree[p];
                a_successeur[p] = 1;
            }

    for (t = 1; t <= N; t++)
    {
        int a_predecesseur = 0;
        for (p = 1; p <= N; p++)
            if (est_pred[p][t])
                a_predecesseur = 1;
        if (!a_predecesseur)
            G->matrice[0][t] = 0;
        if (!a_successeur[t])
            G->matrice[t][omega] = G->duree[t];
    }
    if (N == 0)
        G->matrice[0][omega] = 0;

    return 1;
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

    printf("Points d'entree : ");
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
            printf("%d ", j);
            nb_entrees++;
        }
    }
    if (nb_entrees == 0)
        printf("aucun");
    printf("(total = %d)\n", nb_entrees);

    return nb_entrees;
}

int verifier_sorties(const Graphe* G)
{
    int nb_sommets = G->nb_taches + 2;
    int nb_sorties = 0;

    printf("Points de sortie : ");
    for (int k = 0; k < nb_sommets; k++)
    {
        int nb_suc = 0;
        for (int j = 0; j < nb_sommets; j++)
        {
            if (G->matrice[k][j] != PAS_D_ARC)
                nb_suc++;
        }
        if (nb_suc == 0)
        {
            printf("%d ", k);
            nb_sorties++;
        }
    }
    if (nb_sorties == 0)
        printf("aucun");
    printf("(total = %d)\n", nb_sorties);

    return nb_sorties;
}



int verifier_circuit(const Graphe* G)
{
    int nb_sommets = G->nb_taches + 2;
    int supprime[max_sommets] = {0};
    int nb_supprimes = 0;

    printf("\n* Detection de circuit\n");
    printf("* Methode d'elimination des points d'entree\n");

    while (nb_supprimes < nb_sommets)
    {
        int entrees[max_sommets];
        int nb_entrees = 0;
// recherche des points d'entree
        for (int j = 0; j < nb_sommets; j++)
        {
            if (supprime[j] == 0)
            {
                int nb_pred = 0;
                for (int i = 0; i < nb_sommets; i++)
                {
                    if (supprime[i] == 0 && G->matrice[i][j] != PAS_D_ARC)
                    {
                        nb_pred++;
                    }
                }
                if (nb_pred == 0)
                {
                    entrees[nb_entrees++] = j;
                }
            }
        }

        if (nb_entrees == 0)
        {
            printf("Points d'entree : Aucun\n");
            printf("Il y a un circuit\n");
            return 0;
        }

        //  Afficher les points d'entree trouves
        printf("Points d'entree : ");
        for (int k = 0; k < nb_entrees; k++)
        {
            printf("%d ", entrees[k]);
        }
        printf("\n");

        //  Supprimer ces points d'entree
        printf("Suppression des points d'entree\n");
        for (int k = 0; k < nb_entrees; k++)
        {
            supprime[entrees[k]] = 1;
            nb_supprimes++;
        }

        //  Afficher les sommets restants
        printf("Sommets restants : ");
        if (nb_supprimes == nb_sommets)
        {
            printf("Aucun\n");
        }
        else
        {
            for (int j = 0; j < nb_sommets; j++)
            {
                if (supprime[j] == 0)
                {
                    printf("%d ", j);
                }
            }
            printf("\n");
        }
    }

    printf(" Il n'y a pas de circuit\n");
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
    int entrees = verifier_sommets_entree(G);
    int sorties = verifier_sorties(G);
    int sans_circuit = verifier_circuit(G);
    int sans_arc_negatif = verifier_arc_negatifs(G);

    printf("\n* Verification des proprietes du graphe :\n");

    if (entrees == 1)
        printf("- Un seul point d'entree \n");
    else
        printf("Il y'a %d points d'entree detectes \n", entrees);

    if (sorties == 1)
        printf("- Un seul point de sortie \n");
    else
        printf("Il y'a %d points de sortie detectes\n", sorties);

    if (sans_circuit == 1)
        printf("- Le graphe ne contient pas de circuit\n");
    else
        printf("Circuit détecté dans le graphe !\n");

    if (sans_arc_negatif == 1)
        printf("- Il y'a aucun arc à valeur negative\n");
    else
        printf("Presence d'arc negatif\n");

    if (entrees == 1 && sorties == 1 && sans_circuit == 1 && sans_arc_negatif == 1)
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

    printf("Chemin critique :\n");
    parcourir_chemins_critiques(G, 0, fin, chemin, 0);
}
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



void afficher_matrice(const Graphe* G)
{
    int n = G->nb_taches + 2;
    int i, j;


    afficher_triplets(G);

    printf("\n* Matrice des valeurs :\n");


    printf("    ");
    for (j = 0; j < n; j++)
        printf("%4d", j);
    printf("\n");

    // Une ligne par sommet i
    for (i = 0; i < n; i++)
    {
        printf("%4d", i);
        for (j = 0; j < n; j++)
        {
            if (G->matrice[i][j] != PAS_D_ARC)
                printf("%4d", G->matrice[i][j]);
            else
                printf("%4s", "*");
        }
        printf("\n");
    }
}




// Nombre maximal de sommets
#define MAX 100

void rang(Graphe* G)
{
    int n = G->nb_taches + 2;

    for (int i = 0; i < n; i++)
    {
        G->rang[i] = -1;
    }

    int niveau = 0;
    int restant = n;

    while (restant > 0)
    {
        int entrees[max_sommets];
        int nbEntrees = 0;

        for (int j = 0; j < n; j++)
        {
            if (G->rang[j] == -1)
            {
                bool pred = false;

                for (int i = 0; i < n; i++)
                {
                    if (G->matrice[i][j] != PAS_D_ARC && G->rang[i] == -1)
                    {
                        pred = true;
                        break;
                    }
                }

                if (!pred)
                {
                    entrees[nbEntrees] = j;
                    nbEntrees++;
                }
            }
        }

        if (nbEntrees == 0)
        {
            printf("Circuit detecte !\n");
            return;
        }

        for (int k = 0; k < nbEntrees; k++)
        {
            G->rang[entrees[k]] = niveau;
            restant--;
        }

        niveau++;
    }

    printf("\n* Calcul des rangs\n");
    for (int i = 0; i < n; i++)
    {
        printf("Sommet %d : Rang %d\n", i, G->rang[i]);
    }
}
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





