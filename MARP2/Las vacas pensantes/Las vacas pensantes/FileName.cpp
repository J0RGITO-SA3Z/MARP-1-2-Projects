// Nombre del alumno Jorge Sáez Salto
// Usuario del Juez MAR2083

#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <algorithm>
#include <queue>


int resolver1(const std::vector<int>& v, std::vector<std::vector<int>>& m,const int& i, const int& j,const int& t) {
    if (i > j) { return 0; }
    if (m[i][j] != -1) {
        return m[i][j];
    }
    else {
        if(t == 1){
            if(v[i] > v[j]){
                m[i][j] = resolver1(v, m, i + 1, j, 0);
            }
            else {
                m[i][j] = resolver1(v, m, i, j - 1, 0);  
            }
           
        }
        else {
            m[i][j] = std::max(v[i] + resolver1(v, m, i + 1, j, 1), v[j] + resolver1(v, m, i, j - 1, 1));
        }
    }
    return m[i][j];
     
}


// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada

    int n;
    std::cin >> n;
    if (n == 0) {
        return false;
    }
    std::vector<int> v(n);
    std::vector<std::vector<int>> m(n, std::vector<int>(n,-1));
    for (int i = 0; i < n; i++) {
        std::cin >> v[i]; 
    }

    int sol = (resolver1(v, m, 0, v.size() - 1, 0)); 

    std::cout << sol << '\n'; 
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