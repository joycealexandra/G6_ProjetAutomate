#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <io.h>
#include "G6_graphe.h"

void afficher_fichier_console(const char *chemin)
{
    FILE *f = fopen(chemin, "r");
    if (f == NULL) return;
    int c;
    while ((c = fgetc(f)) != EOF)
    {
        putchar(c);
    }
    fclose(f);
}

int main(void)
{
    Graphe graphe;
    int table;
    int choix;
    char fichier[120];
    char fichier_trace[120];

    do
    {
        printf("\n\t MENU \n");
        printf("1. Tester un graphe\n");
        printf("0. Quitter\n");
        printf("Entrez votre choix :  ");
        choix = -1;
        if (scanf("%d", &choix) != 1)
            choix = -1;
        while (getchar() != '\n');

        switch (choix)
        {
        case 1:
            printf("Entrer le numero de la table :\t ");
            if (scanf("%d", &table) != 1)
            {
                while (getchar() != '\n');
                printf("Cette table n'existe pas\n");
                break;
            }
            while (getchar() != '\n');

            sprintf(fichier, "../Test/table %d.txt", table);
            sprintf(fichier_trace, "../Trace/G6_trace_table_%d.txt", table);


            initialiser_graphe(&graphe);

            if (charger_graphe(fichier, &graphe) == 1)
            {
                // Redirection de stdout vers le fichier de trace
                FILE *f_trace = freopen(fichier_trace, "w", stdout);
                if (f_trace == NULL)
                {
                    freopen("CON", "w", stdout);
                    printf("Impossible de creer %s\n", fichier_trace);
                    break;
                }
                printf("\n* Tableau de contraintes\n");
                afficher_fichier_console(fichier);
                printf("\n");

                afficher_matrice(&graphe);
                int v = verifier_ordonnancement(&graphe);

                if (v == 1)
                {
                    printf("\nCe graphe est un graphe d'ordonnancement.\n");
                    rang(&graphe);
                    calendrier_tot(&graphe);
                    calendrier_tard(&graphe);
                    marges(&graphe);
                    afficher_chemin_critique(&graphe);
                }
                else
                {
                    printf("\nOrdonnancement impossible. Choisissez un autre tableau.\n");
                }

                fflush(stdout);
                freopen("CON", "w", stdout);

                afficher_fichier_console(fichier_trace);
                printf("\n[Trace enregistree dans : %s]\n", fichier_trace);
            }
            else
            {
                printf("Ouverture de %s impossible.\n", fichier);
            }
            break;

        case 0:
            printf("Fin du programme.\n");
            break;

        default:
            printf("Choix invalide ! Choisissez 1 ou 0.\n");
            break;
        }

    } while (choix != 0);

    return 0;
}