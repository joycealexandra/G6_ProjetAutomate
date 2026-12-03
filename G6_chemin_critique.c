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
