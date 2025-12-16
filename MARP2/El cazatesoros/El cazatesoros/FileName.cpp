// Nombre del alumno Jorge Sáez Salto
// Usuario del Juez MAR2083

#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <cmath>
#include "Matriz.h"



int resolver(std::vector<std::pair<int, int>> const& v, Matriz<double>& dt,const int& L, const int& i) {
    if (dt[i][L] != -1) { 
        return dt[i][L]; 
    }
    if (i == 0|| L == 0) { dt[i][L] = 0;}  
    else if (3 * v[i - 1].first > L){
        dt[i][L] = resolver(v, dt, L, i - 1); 
    }
    else {
        dt[i][L] = std::max(resolver(v, dt, L - 3 * v[i - 1].first, i - 1) + v[i - 1].second, resolver(v, dt, L, i - 1));
    }
    return dt[i][L];
}

double mochila(std::vector<std::pair<int,int>> const& objetos, int M, std::vector<bool>& sol) {
    int n = objetos.size();
    Matriz<double> mochila(n + 1, M + 1, -1);
    double valor = resolver(objetos,mochila,M,n);   
    // cálculo de los objetos
    int i = n, j = M;  
    sol = std::vector<bool>(n, false); 
    while (i > 0 && j > 0) { 
        if (mochila[i][j] != mochila[i - 1][j]) { 
            sol[i - 1] = true; j = j - 3*objetos[i - 1].first;   
        }
        --i;
    }
    return valor;
}


// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    int L,N;
    std::cin >> L >> N;
    if (!std::cin)
        return false;

    std::vector<std::pair<int, int>> v(N);
    Matriz<double> matriz(v.size() + 1,L + 1, -1);

    for (int i = 0; i < N; ++i) {
        std::cin >> v[i].first;
        std::cin >> v[i].second;
    }

    std::vector<bool> sol; 
    std::vector<std::pair<int, int>> m;  

    int sol2 = mochila(v,L,sol);   
    for (int i = 0; i < sol.size(); i++) { 
        if (sol[i]) {
            m.push_back(v[i]);
        }
    }

    std::cout << sol2 << "\n"; 
    std::cout << m.size() << "\n";

    for (int i = 0; i < m.size(); i++) { 
        std::cout << m[i].first << " " << m[i].second << "\n";  
    }
    // escribir sol
    std::cout << "---\n";
    return true;
}

int main() {
    // Para la entrada por fichero.
    // Comentar para acepta el reto
#ifndef DOMJUDGE
    std::ifstream in("casos.txt");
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