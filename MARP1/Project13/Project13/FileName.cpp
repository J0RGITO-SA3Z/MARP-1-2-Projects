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


bool dfs(int u, Grafo const& g, std::vector<bool>& visited, std::vector<int>& parent) {
    visited[u] = true;
    std::vector<int> adj = g.ady(u); 
    for (int i = 0; i < adj.size(); ++i) { 
        int v = adj[i];
        if (!visited[v]) {
            parent[v] = u; 
            if (dfs(v, g, visited, parent)) {
                return true;
            }
        }
        else if(parent[u] != v) { 
            return true;
        }
    }
    return false;
}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    int v, e;
    std::cin >> v >> e;
    if (!std::cin)
        return false;
    Grafo g(v) ;  
    std::vector<bool> visited(v, false);
    
    std::unordered_map<std::string, int> mapa;

    std::string u, w;
    for (int i = 0; i < e; i++) {  
        std::cin >> u >> w; 

        auto it = mapa.find(u);
        if (it == mapa.end()) {

        }


        g.ponArista(u, w); 
    }

    bool ciclos = dfs(0, g, visited, parent);
    int i = 0;
    while (!ciclos && i < visited.size()) { 
        ciclos = !visited[i]; 
        i++;
    }

    if (!ciclos) {
        std::cout << "SI\n";
    }
    else {
        std::cout << "NO\n";
    }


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