// JORGE SAEZ SALTO 
// Usuario del Juez MAR2083

#include <iostream>
#include <vector>
#include <unordered_map>
#include <iomanip>
#include <fstream>
#include <algorithm>

const int INF = 1e9;

/*
====================================================================
  Algoritmo de Floyd-Warshall: Seis grados de separacion
====================================================================

Introducción:

En el problema nos piden calcular la distincia maxima de entre cada par de personas que conoforman un grafo.
El algoritmo de Floyd-Warshall permite encontrar las distancias mínimas entre todos los pares de nodos en un grafo ponderado. 
Se basa en el principio de optimalidad de Bellman, el cual establece que cualquier subcamino de un camino más corto también debe ser un camino más corto. Esto permite construir la solución de manera incremental, optimizando distancias progresivamente mediante nodos intermedios.


Definición Matemática:
Sea d[i][j] la distancia mínima entre los nodos i y j.
El algoritmo se define como:

                  { peso de la arista (i, j), si existe una arista directa
    floyd(i,j) =  { infinito, si no hay conexión directa
                  {  min(d[i][j], d[i][k] + d[k][j]), para cada nodo intermedio k


Esta ecuación significa que la distancia mínima entre i y j es la menor entre la distancia directa o la suma de las distancias pasando por un nodo intermedio k.

Justificación del Coste Computacional:
El algoritmo utiliza tres bucles anidados, uno para cada nodo intermedio k y dos más para recorrer la matriz de distancias. Cada actualización de d[i][j] se realiza en tiempo constante O(1), lo que da una complejidad total de O(N^3), donde N es el número de nodos.


*/

// Algoritmo de Floyd-Warshall con programación dinámica
void Floyd(std::vector<std::vector<int>>& G, std::vector<std::vector<int>>& C) { //O(V^3) siendo V el número de vértices
    int V = G.size(); // número de vértices de G
    // Inicialización
    C = G;
    for (int k = 0; k < V; ++k) {
        for (int i = 0; i < V; ++i) {
            for (int j = 0; j < V; ++j) {
                if (C[i][k] < INF && C[k][j] < INF) {
                    C[i][j] = std::min(C[i][j], C[i][k] + C[k][j]); //Si es mejor pasando por K actualizamos el valor
                }
            }
        }
    }
}

// Resuelve un caso de prueba, leyendo de la entrada la configuración y escribiendo la respuesta
bool resuelveCaso() {
    int v, e;
    std::cin >> v >> e;
    if (!std::cin) return false;

    std::vector<std::vector<int>> G(v, std::vector<int>(v, INF));
    for (int i = 0; i < v; i++) {
        G[i][i] = 0;
    }

    std::vector<std::vector<int>> C(v, std::vector<int>(v, INF));
    std::unordered_map<std::string, int> mapa;
    int index = 0;
    std::string u, w;

    for (int i = 0; i < e; i++) {
        std::cin >> u >> w;

        if (mapa.find(u) == mapa.end()) { //si es un vértice nuevo incrementamos index
            mapa[u] = index++;
        }
        if (mapa.find(w) == mapa.end()) { //si es un vértice nuevo incrementamos index
            mapa[w] = index++;
        }

        int idxU = mapa[u], idxW = mapa[w];
        G[idxU][idxW] = std::min(G[idxU][idxW], 1);
        G[idxW][idxU] = std::min(G[idxW][idxU], 1);
    }

    Floyd(G, C);
    int maxDist = 0;
    bool disconnected = false;

    for (int i = 0; i < v && !disconnected; ++i) { //calculamos la maxima distacia entre cada par de evrtices con el vector de distancias resultante.
        for (int j = 0; j < v; ++j) {              // coste O(v^2) siendo v el numeor de vertices
            if (C[i][j] == INF) {
                disconnected = true;
                break;
            }
            maxDist = std::max(maxDist, C[i][j]);
        }
    }

    if (disconnected) {
        std::cout << "DESCONECTADA\n";
    }
    else {
        std::cout << maxDist << '\n';
    }

    return true;
}

int main() {


    while (resuelveCaso());



    return 0;
}
