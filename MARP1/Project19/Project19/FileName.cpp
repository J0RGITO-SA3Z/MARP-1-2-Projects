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


class Calculo { 

public:

    Calculo(){}

    int adyacente(int v, int i) {
        switch (i) {
        case 0: return (v + 1) % 10000; // + 1
        case 1: return (v * 2) % 10000; // * 2
        case 2: return v / 3; // / 3
        }
    }

    int calculator(int origen, int destino) { 
        if (origen == destino) return 0;
        std::vector<int> distancia(10000, 1e9);
        distancia[origen] = 0; 
        std::queue<int> cola; cola.push(origen); 
        while (!cola.empty()) {
            int v = cola.front(); cola.pop();
            for (int i = 0; i < 3; ++i) {
                int w = adyacente(v, i);
                if (distancia[w] == 1e9) {
                    distancia[w] = distancia[v] + 1;
                    if (w == destino) return distancia[w];
                    else cola.push(w);
                }
            }
        }
    }
};

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    int p1, p2;
    std::cin >> p1 >> p2;
    if (!std::cin) {
        return false;
    }
    Calculo g;
    int sol;
    sol = g.calculator(p1, p2); 
    std::cout << sol << '\n';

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