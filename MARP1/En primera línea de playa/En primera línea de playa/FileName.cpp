// Nombre del alumno Jorge Sáez Salto
// Usuario del Juez MAR168
// En primera línea de playa


#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <algorithm>


typedef struct tBuilding {
    int inicio;
    int finale;

    bool operator<(const tBuilding& other) const { 
        if (finale == other.finale) {
            return inicio < other.inicio;
        }
        return finale < other.finale;
    }
};


// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    int n;
    std::cin >> n;
    if (n == 0)
        return false;

    std::vector<tBuilding> v(n);

    for (int i = 0; i < n; i++) {
        std::cin >> v[i].inicio;
        std::cin >> v[i].finale;
    }

    std::sort(v.begin(), v.end());
    int tunel = -1;
    int num_tuneles = 0;
    for(int i = 0;  i < v.size(); i++){
        if (v[i].inicio >= tunel) {
            tunel = v[i].finale;
            num_tuneles++;
        }
    }

    // escribir sol
    std::cout << num_tuneles << '\n';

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
