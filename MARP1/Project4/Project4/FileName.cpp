// Nombre del alumno Jorge Sáez Salto
// Usuario del Juez MAR168
//Grupo 28


#include <iostream>
#include <iomanip>
#include <fstream>
#include <queue>

typedef struct tTarea {
    int ini;
    int fin;
    int p;
    bool periodica;

    bool operator<(const tTarea& other) const {
        return ini > other.ini;
    }
};

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    int n, m, t;
    std::cin >> n >> m >> t;
    if (!std::cin)
        return false;

    std::priority_queue<tTarea> cola;
    tTarea elem;
    for (int i = 0; i < n; i++) {
        std::cin >> elem.ini;
        std::cin >> elem.fin;
        elem.periodica = false;
        cola.push(elem);
    }

    for (int a = 0; a < m; a++) {
        std::cin >> elem.ini; 
        std::cin >> elem.fin;  
        std::cin >> elem.p;
        elem.periodica = true;
        cola.push(elem);
    }

    bool colision = false;
    int act = 0;
    while (!cola.empty() && cola.top().ini < t && !colision) {
        elem = cola.top();
        cola.pop();
        if (act > elem.ini) {
            colision = true; 
        }
        act = elem.fin; 
        if (elem.periodica) {
            elem.ini += elem.p;
            elem.fin += elem.p;
            cola.push(elem);
        }
    }

    // escribir sol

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