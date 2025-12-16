// Nombre del alumno Jorge Sáez Salto
// Ordenando a los pacientes en urgencias


#include <iostream>
#include <iomanip>
#include <fstream>
#include <queue>
#include <vector>


typedef struct tCompra {

    int tiempo;
    int caja;

    bool operator<(const tCompra& other) const {

        if (tiempo == other.tiempo) { 
            return caja > other.caja; 
        }

        return tiempo > other.tiempo;
    }

};


// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    int c,n;
    std::cin >> c >> n;
    if (c == 0 && n == 0)
        return false;

    std::priority_queue<tCompra> cola;

    tCompra elem;
    for (int i = 1; i <= c; i++) {
        elem.caja = i;
        elem.tiempo = 0;
        cola.push(elem);
    }

    int tiempo;
    for (int i = 0; i < n; i++) {
        std::cin >> tiempo;
        elem = cola.top(); 
        cola.pop();
        elem.tiempo += tiempo;
        cola.push(elem);
    }


    std::cout << cola.top().caja << '\n';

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
