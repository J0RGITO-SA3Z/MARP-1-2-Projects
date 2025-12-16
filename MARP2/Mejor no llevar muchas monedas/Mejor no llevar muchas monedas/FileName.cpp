// Nombre del alumno Jorge Sáez Salto
// Usuario del Juez MAR2083

#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <algorithm>
#include <unordered_map>



int devolver_cambio(std::vector<int> const& M, int C) {
    int n = M.size();
    std::vector<int> monedas(C + 1, 1e9);
    monedas[0] = 0;
    // calcular la matriz sobre el propio vector
    for (int i = 1; i <= n; ++i) {
        for (int j = C; j >= M[i - 1]; --j) {
            monedas[j] = std::min(monedas[j], monedas[j - M[i - 1]] + 1);
        }
    }
    return (monedas[C] == 1e9) ? -1 : monedas[C];
}


// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    int N, L;
    std::cin >> N >> L;
    if (!std::cin)
        return false;

    std::vector<int> l;
    std::vector<int> e;
    int elem;
    int valor;
    for (int i = 0; i < N; i++) {
        std::cin >> elem;
        std::cin >> valor;
        l.push_back(elem);
        e.push_back(valor);
    }

    int sol = devolver_cambio(l, L);

    // escribir sol
    if (sol != -1) {
        std::cout << "SI " << " " << sol << '\n';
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