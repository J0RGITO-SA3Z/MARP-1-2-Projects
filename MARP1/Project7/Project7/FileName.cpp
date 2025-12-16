// Nombre del alumno Jorge Sáez Salto
// Usuario del Juez MAR168
// Grupo 28


#include <iostream>
#include <iomanip>
#include <fstream>
#include <unordered_map>
#include <vector>
#include "IndexPQ.h"


typedef struct tTendencia {
    int p;
    std::string nombre;
    int ord;
    int rec;

    bool operator<(const tTendencia& other) const {
        if (p == other.p) {
            return rec > other.rec;  
        }
        return p > other.p;
    }
};

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    int n;
    std::cin >> n;
    if (!std::cin)
        return false;

    std::unordered_map<std::string, tTendencia> mapa; 
    IndexPQ<tTendencia> cola(n); 

    std::string opt;
    tTendencia elem;
    int j = 1;
    std::vector<tTendencia> sol;

    for (int i = 0; i < n; i++) {  
        std::cin >> opt;  
        if (opt == "C") {
            std::cin >> elem.nombre;
            std::cin >> elem.p;  
            elem.rec = i;
            auto it = mapa.find(elem.nombre);
            if (it != mapa.end()) { 
               it->second.p += elem.p;   
               it->second.rec = elem.rec;
                cola.update(it->second.ord, it->second);
            }
            else {
                elem.ord = i;  
                mapa[elem.nombre] = elem;   
                cola.push(elem.ord, elem);  
            }
        }
        else if (opt == "E") {
            std::cin >> elem.nombre;
            std::cin >> elem.p;  
            elem.p = mapa[elem.nombre].p - elem.p;  
            mapa[elem.nombre].p = elem.p; 
            elem.ord = mapa[elem.nombre].ord; 
            elem.rec = mapa[elem.nombre].rec;
            cola.update(mapa[elem.nombre].ord, elem); 
        }
        else {
            j = 1;
            while (!cola.empty() && j < 4 && cola.top().prioridad.p > 0) {
                elem = cola.top().prioridad; 
                std::cout << j << " " << elem.nombre << '\n';
                sol.push_back(elem);
                cola.pop();
                j++;
            }
            for (int c = 0; c < sol.size(); c++) {
                cola.push(sol[c].ord, sol[c]);
            }
            sol.clear();
        }
    }
    std::cout <<"---\n"; 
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