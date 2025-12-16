// Jorge Sáez Salto Grupo 28
// Usuario del Juez: MAR168
// Problema 2

#include <iostream>
#include <fstream>
#include <stdexcept>
#include "TreeSet_AVL.h"


// resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {

    int n;
    int m;
    std::cin >> n;
    if (n == 0) {
        return false;
    }

    Set<int> arbol; 

    int elem;
    for (int i = 0; i < n; i++) {
        std::cin >> elem; 
        arbol.insert(elem); 
    }

    std::cin >> m;
    int p;
    int sol;
    for (int j = 0; j < m; j++) {
        std::cin >> p;
        try {
            sol = arbol.kesimo(p);
            std::cout << sol << "\n";
        }
        catch(std::domain_error& e){
            std::cout << e.what() << '\n';
        }
    }
    std::cout << "---\n";   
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

