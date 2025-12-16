//¡Las noticias vuelan!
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


int dfs(const int& u, Grafo const& g, std::vector<bool>& visited) {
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
bool resuelveCaso() {
    // leer los datos de la entrada
    int v, gr;
    std::cin >> v >> gr;

    if (!std::cin) {
        return false;
    }

    Grafo g(v);
    std::queue<int> l;  
    std::vector<bool> visited(v, false);
    std::vector<int> grupo(gr,-1);
    std::vector<int> clases(v, -1); 

    int u, w, n;
    int p1, p2;
    for (int i = 0; i < gr; i++) {
        std::cin >> n;
        for (int a = 0; a < n; a++) {
            std::cin >> u;
            u--;
            clases[u] = i;  
            l.push(u);  
            if (l.size() == 2) {
                p1 = l.front(); l.pop(); 
                p2 = l.front();
                g.ponArista(p1, p2);  
            }
        }
        if (!l.empty()) { l.pop();}
    }

    int cont;
    for (int i = 0; i < v; i++) {
        if (clases[i] == -1) {
            visited = std::vector<bool>(v, false); 
            cont = dfs(i, g, visited); 
        }
        else if (grupo[clases[i]] == -1) {  
            visited = std::vector<bool>(v, false); 
            cont = dfs(i, g, visited); 
            grupo[clases[i]] = cont; 
        }
        else {
            cont = grupo[clases[i]];
        }
        std::cout << cont << ' '; 
    }

    std::cout << '\n';

    return true;
}

int main() {
    // Para la entrada por fichero.
    // Comentar para acepta el reto
#ifndef DOMJUDGE
    std::ifstream in("datos.txt");
    auto cinbuf = std::cin.rdbuf(in.rdbuf()); //save old buf and redirect std::cin to casos.txt
#endif 


    while (resuelveCaso())
        ;


    // Para restablecer entrada. Comentar para acepta el reto
#ifndef DOMJUDGE // para dejar todo como estaba al principio
    std::cin.rdbuf(cinbuf);
    system("PAUSE");
#endif

    return 0;
}