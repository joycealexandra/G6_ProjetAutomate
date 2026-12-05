#include <G6_graphe.h>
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


void afficher_matrice(const Graphe* G)
{
    int n = G->nb_taches + 2;
    int i, j;

    printf("\n ETAPE 2 : graphe d'ordonnancement\n");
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