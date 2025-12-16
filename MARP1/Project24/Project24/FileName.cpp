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
#include "Digrafo.h"


// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // Leer el número de vértices (n) y aristas (k)
    int n, k;
    std::cin >> n >> k;

    // Si no hay más datos de entrada, terminamos la ejecución
    if (!std::cin)
        return false;

    // Vector para contar el número de entradas a cada vértice
    std::vector<int> v(n, 0);

    // Creamos un grafo dirigido con n vértices
    Digrafo Dg(n);
    int p1, p2;

    // Leer las aristas del grafo
    for (int i = 0; i < k; i++) {
        std::cin >> p1 >> p2;

        // Añadir una arista del vértice p2 al vértice p1
        Dg.ponArista(p2, p1);

        // Incrementar el contador de entradas al vértice p1
        v[p1]++;
    }

    int sumidero = -1; // Variable para almacenar el vértice que sea sumidero

    // Buscamos un posible sumidero
    for (int i = 0; i < n; i++) { //Coste lineal en el numero de vértices O(v)
        // Un vértice es sumidero si:
        // 1. No tiene aristas que salgan de él (v[i] == 0).
        // 2. Está conectado por aristas entrantes desde todos los otros vértices (Dg.ady(i).size() == n - 1).
        if (v[i] == 0 && Dg.ady(i).size() == n - 1) {
            sumidero = i; // Guardamos el vértice como posible sumidero
        }
    }

    // Escribir el resultado
    if (sumidero == -1) {
        // Si no hay sumidero, se imprime "NO"
        std::cout << "NO\n";
    }
    else {
        // Si se encuentra un sumidero, se imprime "SI" seguido del vértice sumidero
        std::cout << "SI " << sumidero << '\n';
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
