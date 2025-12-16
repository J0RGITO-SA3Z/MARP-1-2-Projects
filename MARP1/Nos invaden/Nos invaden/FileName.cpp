//Nos Invaden
// Nombre del alumno Jorge Sáez Salto
// Usuario del Juez MAR168


#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <algorithm>


// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    int n;
    std::cin >> n;
    if (!std::cin)
        return false;

    std::vector<int> atacantes(n);
    std::vector<int> defensores(n);

    for (int i = 0; i < n; i++) {
        std::cin >> atacantes[i];
    }
    for (int i = 0; i < n; i++) {
        std::cin >> defensores[i];
    }

    std::sort(atacantes.begin(), atacantes.end()); 
    std::sort(defensores.begin(), defensores.end());  
    int j = 0, k = 0, victorias = 0;
    while (j < n && k < n) {
        if (atacantes[j] > defensores[k]) {
            k++;
        }
        else {
            victorias++;
            j++; k++;
        }
    }

    // escribir sol
    std::cout << victorias << '\n';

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