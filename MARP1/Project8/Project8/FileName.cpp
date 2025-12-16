// Jorge Sáez Salto Grupo 28

#include <iostream>
#include <fstream>
#include "bintree_eda.h"

typedef struct tRama {
    bool avl;
    int h;
    int max;
    int min;
};

int absvalue(const int& n) {
    if (n < 0) {
        return -n;
    }
    return n;
}


int max(const int& a, const int& b) {
    if (a > b) {
        return a;
    }
    return b;
}


int min(const int& a, const int& b) {
    if (a < b) {
        return a;
    }
    return b;
}


tRama resolver(bintree<int> r) {
    tRama sol;

    if (r.empty()) {
        sol.avl = true;
        sol.h = 0;
    }
    else if (r.left().empty() && r.right().empty()) {
        sol.avl = true;
        sol.max = r.root();
        sol.min = r.root();
        sol.h = 1;
    }
    else {

        tRama izq; 
        tRama der;

        if (r.left().empty()) {
            der = resolver(r.right());

            sol.avl = (der.h <= 1 && der.avl && r.root() < der.min);

            sol.h = der.h + 1;
            sol.max = der.max;
            sol.min = r.root();

        }
        else if (r.right().empty()) {
            izq = resolver(r.left());

            sol.avl = (izq.h <= 1 && izq.avl && r.root() > izq.max);

            sol.h = izq.h + 1;
            sol.max = r.root();
            sol.min = izq.min;

        }
        else {

            izq = resolver(r.left());
            der = resolver(r.right());

            sol.avl = (absvalue(izq.h - der.h) <= 1 && izq.avl && der.avl && r.root() > izq.max && r.root() < der.min);

            sol.h = max(izq.h, der.h) + 1;
            sol.max = max(izq.max, der.max);
            sol.min = min(izq.min, der.min);

        }
    }
    return sol;
}

// resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
void resuelveCaso() {

    // leer los datos de la entrada
    bintree<int> arbol;
    arbol = leerArbol(-1);

    tRama sol = resolver(arbol);

    if (sol.avl) {
        std::cout << "SI" << std::endl;
    }
    else {
        std::cout << "NO" << std::endl;
    }
}

int main() {
    // ajustes para que cin extraiga directamente de un fichero
#ifndef DOMJUDGE
    std::ifstream in("datos.txt");
    auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif

    int numCasos;
    std::cin >> numCasos;
    for (int i = 0; i < numCasos; ++i)
        resuelveCaso();

    // para dejar todo como estaba al principio
#ifndef DOMJUDGE
    std::cin.rdbuf(cinbuf);
    system("PAUSE");
#endif
    return 0;
}
