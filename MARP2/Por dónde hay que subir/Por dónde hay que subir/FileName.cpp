// Nombre del alumno Jorge Sáez Salto
// Usuario del Juez MAR2083

#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <unordered_map>
#include "Matriz.h"
#include "EnterosInf.h"



int cam_maximo(const Matriz<int>& matriz, Matriz<int>& Q, int i, int j) {

    int sol;
    if (i == matriz.numcols()) {
        sol = 0;
    }
    else {
        if (Q[i][j] != -1) {
            sol = Q[i][j];
        }
        else {
            int up = 0, dleft = 0, dright = 0;
            if (i != matriz.numcols() - 1) {
                up = cam_maximo(matriz, Q, i + 1, j);
            }
            if (j != matriz.numcols() - 1) {
                dright = cam_maximo(matriz, Q, i + 1, j + 1);
            }
            if (j > 0) {
                dleft = cam_maximo(matriz, Q, i + 1, j - 1);
            }
            if (i != matriz.numcols() - 1) {
                up = cam_maximo(matriz, Q, i + 1, j);
            }

            sol = std::max(std::max(up, dleft), dright) + matriz[i][j];
            Q[i][j] = sol;
        }
    }

    return sol;
}


std::pair<int,int> resolver(const Matriz<int>& matriz) { 
    Matriz<int> dt(matriz.numfils(), matriz.numcols(), -1);
    int maxi = 0;
    int ind = 0;
    int valor;
    for (int i = 0; i < matriz.numcols(); i++) {   
        valor = cam_maximo(matriz, dt, 0, i);
        if (valor > maxi) {
            maxi = valor; 
            ind = i + 1;
        }

    }
    return { maxi,ind };
}


// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    int N;
    std::cin >> N;
    if (!std::cin)
        return false;

    Matriz<int> matriz(N, N, 0); 
    std::unordered_map<int, int> mapa; 

    int elem;
    int valor;
    for (int i = N - 1; i >= 0; i--) {
        for (int j = 0; j < N; j++){
            std::cin >> matriz[i][j];
        }
    }

    std::pair<int,int> sol = resolver(matriz); 

    // escribir sol
    std::cout  <<sol.first <<" "<< sol.second << '\n';    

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