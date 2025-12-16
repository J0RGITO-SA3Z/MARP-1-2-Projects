//Un nodo muy muy lejano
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


class Redes {

    // escribe aquí los atributos privados
    Grafo g; 
    int v;
   
public:

    Redes(int ver) : g(ver) { v = ver; }

   void ponArista(int a, int b) {
       g.ponArista(a, b); 
   }

   int dfs(const int& u, std::vector<bool>& visited) {
       visited[u] = true;
       int sol = 1;
       std::vector<int> adj = g.ady(u);
       for (int i = 0; i < adj.size(); ++i) {
           int v = adj[i];
           if (!visited[v]) {
               sol += dfs(v, visited);
           }
       }
       return sol;
   }

   int bfs(const int& u) {
       std::vector<bool> visited(v, false);  // Vector de visitados
       std::queue<int> q;  // Cola para BFS

       visited[u] = true;  // Marcamos el nodo `u` como visitado
       q.push(u);          // Añadimos el nodo `u` a la cola

       int sol = 1;  // Contador de nodos visitados

       while (!q.empty()) {
           int current = q.front();
           q.pop();

           // Obtenemos todos los nodos adyacentes a `current`
           std::vector<int> adj = g.ady(current);

           for (int i = 0; i < adj.size(); ++i) {
               int v = adj[i];
               if (!visited[v]) {
                   visited[v] = true;  // Marcamos `v` como visitado
                   q.push(v);          // Lo añadimos a la cola
                   sol++;              // Incrementamos el contador
               }
           }
       }

       return sol;  // Devolvemos el número total de nodos visitados
   }

   int far_node(const int& u, const int& d) {
       std::vector<bool> visited(v, false);  // Vector de visitados 
       std::queue<std::pair<int,int>> q;  // Cola para BFS 
       visited[u] = true;  // Marcamos el nodo `u` como visitado
       q.push({ u,d });          // Añadimos el nodo `u` a la cola
       int sol = 1;  // Contador de nodos visitados
       while (!q.empty()) {

           std::pair<int, int> current = q.front();q.pop(); 

           // Obtenemos todos los nodos adyacentes a `current`
           std::vector<int> adj = g.ady(current.first);
           for (int i = 0; i < adj.size(); ++i) {
               int v = adj[i];
               if (!visited[v] && current.second > 0) {
                   visited[v] = true;  // Marcamos `v` como visitado
                   q.push({ v,current.second - 1}); // Lo añadimos a la cola
                   sol++;              // Incrementamos el contador
               }
           }
       }
       int solucion = v - sol;
       return solucion;  // Devolvemos el número total de nodos visitados 
   }


};

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    int v, gr;
    std::cin >> v >> gr;

    if (!std::cin) {
        return false;
    }

    Redes g(v); 
    std::queue<int> l;
    std::vector<bool> visited(v, false);

    int p1, p2;
    for (int i = 0; i < gr; i++) {
        std::cin >> p1 >> p2; 
        p1--; p2--;
        g.ponArista(p1, p2);
    }

    int cont;
    int sol;
    std::cin >> cont; 
    for (int i = 0; i < cont; i++) {
        std::cin >> p1 >> p2; 
        p1--;
        sol = g.far_node(p1, p2);
        std::cout << sol << '\n';
    }
    std::cout << "---" << '\n';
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