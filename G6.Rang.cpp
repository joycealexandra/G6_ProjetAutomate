#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <string>

using namespace std;

vector<int> calculerRangs(vector<vector<int>> matrice)
{
    // Nombre de sommets
    int n = matrice.size();

    // Tous les rangs sont inconnus au depart
    vector<int> rang(n, -1);

    int niveau = 0;
    int restant = n;

    // Tant qu'il reste des sommets a traiter
    while (restant > 0)
    {
        vector<int> entrees;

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
                    }
                }

                // Ajouter les sommets sans predecesseur
                if (pred == false)
                {
                    entrees.push_back(j);
                }
            }
        }

        // Si aucun point d'entree, il y a un circuit
        if (entrees.empty())
        {
            cout << "Circuit detecte !" << endl;
            return {};
        }

        // Donner le meme rang aux points d'entree
        for (int k = 0; k < (int)entrees.size(); k++)
        {
            rang[entrees[k]] = niveau;
            restant--;
        }

        // Passer au rang suivant
        niveau++;
    }

    return rang;
}

void afficherRangs(vector<int> rang)
{
    // Afficher le rang de chaque sommet
    for (int i = 0; i < (int)rang.size(); i++)
    {
        cout << "Sommet " << i
             << " : Rang " << rang[i] << endl;
    }
}

int main()
{
    string nom, ligne;

    // Demander le nom du fichier
    cout << "Nom du fichier : ";
    getline(cin, nom);

    // Ouvrir le fichier
    ifstream fichier(nom);

    if (!fichier)
    {
        cout << "Fichier introuvable !" << endl;
        return 1;
    }

    vector<vector<int>> taches;

    // Lire les lignes du fichier
    while (getline(fichier, ligne))
    {
        istringstream lecture(ligne);

        vector<int> valeurs;
        int x;

        // Recuperer les nombres de la ligne
        while (lecture >> x)
        {
            valeurs.push_back(x);
        }

        // Enregistrer les lignes non vides
        if (!valeurs.empty())
        {
            taches.push_back(valeurs);
        }
    }

    // Nombre de taches
    int N = taches.size();

    // Tableau des durees
    vector<int> durees(N + 2, 0);

    // Creation de la matrice
    // -1 signifie absence d'arc
    vector<vector<int>> matrice(N + 2,
                               vector<int>(N + 2, -1));

    // Enregistrer les durees
    for (int i = 0; i < N; i++)
    {
        durees[taches[i][0]] = taches[i][1];
    }

    // Construire les arcs
    for (int i = 0; i < N; i++)
    {
        int j = taches[i][0];

        // Relier les taches sans predecesseur a 0
        if (taches[i].size() == 2)
        {
            matrice[0][j] = 0;
        }

        // Relier chaque predecesseur a sa tache
        for (int k = 2; k < (int)taches[i].size(); k++)
        {
            int p = taches[i][k];

            matrice[p][j] = durees[p];
        }
    }

    // Ajouter les arcs vers le sommet final
    for (int i = 1; i <= N; i++)
    {
        bool successeur = false;

        for (int j = 1; j <= N; j++)
        {
            if (matrice[i][j] != -1)
            {
                successeur = true;
            }
        }

        // Si la tache n'a aucun successeur
        if (successeur == false)
        {
            matrice[i][N + 1] = durees[i];
        }
    }

    // Calculer les rangs
    vector<int> rangs = calculerRangs(matrice);

    // Afficher les rangs
    afficherRangs(rangs);

    return 0;
}
