//Sumidero en un grafo dirigido
//JORGE SAEZ SALTO 
//GRUPO 28

#include <iostream>
#include <limits>
#include <vector>
#include <algorithm>
#include <queue>
#include <deque>
#include <unordered_map>
#include <iomanip>
#include <fstream>
#include "GrafoValorado.h"

class Calculo {

    // escribe aquí los atributos privados
    GrafoValorado<int> g;
    int v;

public:

    Calculo(int ver) : g(ver) { 
        v = ver; 
    }

    void ponArista(int a, int b, int value) {
        Arista<int> arista(a, b, value);
        g.ponArista(arista); 
    }

    bool bfs(const int& u, const int& d,int value) {
        std::vector<bool> visited(v, false);  // Vector de visitados 
        std::queue<int> q;  // Cola para BFS 

        visited[u] = true;  // Marcamos el nodo u como visitado
        q.push(u);          // Añadimos el nodo u a la cola

        bool encontrado = false;
        while (!q.empty() && !encontrado) { 
            int current = q.front();
            q.pop();
            if (current == d) {
                encontrado = true;
            }
            else {
                // Obtenemos todos los nodos adyacentes a cu rrent
                std::vector<Arista<int>> adj = g.ady(current); 
                visited[current] = true;
                for (int i = 0; i < adj.size(); ++i) {
                    Arista<int> v = adj[i];
                    if (!visited[v.otro(current)] && v.valor() >= value) {
                        q.push(v.otro(current));          // Lo añadimos a la cola 
                    }
                }
            }
        }

        return encontrado;  // Devolvemos el número total de nodos visitados 
    }

};

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // Leer el número de vértices (n) y aristas (k)
    int n, k;
    std::cin >> n >> k;

    // Si no hay más datos de entrada, terminamos la ejecución
    if (!std::cin)
        return false;

    Calculo g(n);
    int p1, p2, val;
    for (int i = 0; i < k; i++) {
        std::cin >> p1 >> p2 >> val;
        p1--; p2--;
        g.ponArista(p1, p2, val);
    }
  
    int pre;
    std::cin >> pre;
    bool sol;
    for (int i = 0; i < pre; i++){
        std::cin >> p1 >> p2 >> val;
        p1--; p2--;
        sol = g.bfs(p1, p2, val); 
        if (sol) {
            std::cout << "SI\n";
        }
        else {
            std::cout << "NO\n";
        }
    }

    return true; // Indicar que el caso se resolvió correctamente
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
