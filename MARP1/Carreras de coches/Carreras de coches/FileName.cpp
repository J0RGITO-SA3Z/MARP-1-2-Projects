// Nombre del alumno Jorge Sáez Salto
// Usuario del Juez MAR168
// Carreras de coches


#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <algorithm>
#include <stack>
#include <cmath> 


// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
void resuelveCaso() {
    // leer los datos de la entrada
    int n, v;
    std::cin >> n >> v;

    std::vector<int> l(n);

    int elem;
    for (int i = 0; i < n; i++) {
        std::cin >> l[i];
    }

    std::sort(l.begin(), l.end());
  
    int j = l.size() - 1, i = 0;
    int sol = 0;
    while (i < j) {
        if((l[i] + l[j]) >= v){ 
            j--;
            sol++;
        }
        i++;
    }

    std::cout << sol << '\n'; 
}

int main() {
    // Para la entrada por fichero.
    // Comentar para acepta el reto
#ifndef DOMJUDGE
    std::ifstream in("datos.txt");
    auto cinbuf = std::cin.rdbuf(in.rdbuf()); //save old buf and redirect std::cin to casos.txt
#endif 


    int numCasos;
    std::cin >> numCasos;
    for (int i = 0; i < numCasos; ++i)
        resuelveCaso();


    // Para restablecer entrada. Comentar para acepta el reto
#ifndef DOMJUDGE // para dejar todo como estaba al principio
    std::cin.rdbuf(cinbuf);
    system("PAUSE");
#endif

    return 0;
}