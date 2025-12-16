// Nombre del alumno Jorge Sáez Salto
// Usuario del Juez MAR168
//Grupo 28


#include <iostream>
#include <iomanip>
#include <fstream>
#include <queue>
#include <unordered_map>

typedef struct tTendencia {
    int p;
    int ord;

    bool operator<(const tTendencia& other) const { 
        if (p == other.p) { 
            return ord < other.ord; 
        }
        return p < other.p; 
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
    std::priority_queue<int> cola; 
   
    char opt; 
    std::string nombre;
    int cant;

    for (int i = 0; i < n; i++) {
        std::cin >> opt;
        std::cin >> nombre;
        std::cin >> cant;
        if (opt == 'TC') {
            
            

        }
        else if (opt == 'C') {
            
        }
        else{

        }
    }








    if (colision) {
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