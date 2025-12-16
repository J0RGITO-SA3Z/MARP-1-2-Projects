// Nombre del alumno Jorge Sáez Salto
// Usuario del Juez MAR2083


#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include "EnterosInf.h"


// función que resuelve el problema
std::pair<EntInf, EntInf> calcular_potencia_minima(int N, int PMax, int PMin, std::vector<std::pair<int, int>> bombillas) {
    // Inicializamos la tabla dp con infinito
    std::vector<EntInf> dp(PMax + 1, Infinito);
    dp[0] = 0;  // Coste 0 para potencia 0

    // Llenamos la tabla dp
    for (int i = 0; i < N; ++i) {
        int potencia = bombillas[i].first;
        int coste = bombillas[i].second;
        for (int j = PMax; j >= potencia; --j) {
            for (int k = 1; j >= k * potencia; ++k) {
                if (dp[j - potencia * k] != Infinito) {
                    dp[j] = std::min(dp[j], dp[j - (k * potencia)] + (k * coste));
                }
            }
        }
    }

    /*for (int i = 0; i < N; ++i) {
        int potencia = bombillas[i].first;
        int coste = bombillas[i].second;
        for(int k = 1; k * potencia <= PMax; ++k) {
            for (int j = PMax; j >= potencia*k; --j) {
                if (dp[j - potencia*k] != INT_MAX) {
                    dp[j] = std::min(dp[j], dp[j - (k * potencia)] + (k * coste));
                }
            }
        }
    }*/

    // Buscamos la potencia con el menor coste en el rango [PMin, PMax]
    EntInf min_cost = Infinito;
    EntInf best_potencia = -1;
    for (int i = PMin; i <= PMax; ++i) {
        if (dp[i] < min_cost) {
            min_cost = dp[i];
            best_potencia = i;
        }
    }

    return { min_cost, best_potencia };
}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    int N, PMax, PMin;
    std::cin >> N >> PMax >> PMin;
    if (!std::cin)
        return false;

    std::vector<std::pair<int, int>> bombillas(N); //<potencia, coste>

    for (int i = 0; i < N; i++) {
        std::cin >> bombillas[i].first;
    }

    for (int i = 0; i < N; i++) {
        std::cin >> bombillas[i].second;
    }

    std::pair<EntInf, EntInf> sol = calcular_potencia_minima(N, PMax, PMin, bombillas);

    // escribir sol
    if (sol.first == Infinito) {
        std::cout << "IMPOSIBLE\n";
    }
    else {
        std::cout << sol.first << " " << sol.second << '\n';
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


    while (resuelveCaso());


    // Para restablecer entrada. Comentar para acepta el reto
#ifndef DOMJUDGE // para dejar todo como estaba al principio
    std::cin.rdbuf(cinbuf);
    system("PAUSE");
#endif

    return 0;
}