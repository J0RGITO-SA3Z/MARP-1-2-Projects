//Arboles libres
//JORGE SAEZ SALTO MIGUEL XUCLA HERRERO
//GRUPO 28

#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include <unordered_map>
#include <iomanip>
#include <fstream>
#include "Grafo.h"


int dfs(int u, Grafo const& g, std::vector<bool>& visited) {
    visited[u] = true;
    int sol = 1;
    std::vector<int> adj = g.ady(u);
    for (int i = 0; i < adj.size(); ++i) {
        int v = adj[i];
        if (!visited[v]) {  
            sol += dfs(v, g, visited);
        }
    }
    return sol;
}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
void resuelveCaso() {
    // leer los datos de la entrada
    int v, e;
    std::cin >> v >> e;

    Grafo g(v);
    std::vector<bool> visited(v, false);

    int u, w;
    for (int i = 0; i < e; i++) {
        std::cin >> u >> w;
        u--;
        w--;
        g.ponArista(u, w);
        g.ponArista(w, u);
    }
    int i = 0;
    int max = 0;
    int cont = 0;
    while (i < visited.size()) {
        if (!visited[i]) {
            cont = dfs(i, g, visited);
            if (cont > max) {
                max = cont;
            }
        }
        i++;
    }
    std::cout << max << '\n';
}

int main() {
    // Para la entrada por fichero.
    // Comentar para acepta el reto
#ifndef DOMJUDGE
    std::ifstream in("datos.txt");
    auto cinbuf = std::cin.rdbuf(in.rdbuf()); //save old buf and redirect std::cin to casos.txt
#endif 


    int numCasos;
    std::cin >> numCasos;
    for (int i = 0; i < numCasos; ++i)
        resuelveCaso();


    // Para restablecer entrada. Comentar para acepta el reto
#ifndef DOMJUDGE // para dejar todo como estaba al principio
    std::cin.rdbuf(cinbuf);
    system("PAUSE");
#endif

    return 0;
}