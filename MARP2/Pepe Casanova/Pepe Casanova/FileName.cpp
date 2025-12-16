// Nombre del alumno Jorge Sáez Salto
// Usuario del Juez MAR2083

#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <algorithm>
#include <queue>


struct Objeto {
    double peso, valor;
};
struct Nodo {
    std::vector<bool> sol;
    int k;
    double peso1; // peso acumulado 
    double peso2; // peso acumulado 
    double beneficio; // valor acumulado
    double beneficio_est; // prioridad
    bool operator<(Nodo const& otro) const {
        return otro.beneficio_est > beneficio_est;
    }
};

bool comparar(const Objeto& a, const Objeto& b) {
    return (a.valor / a.peso) > (b.valor / b.peso);
}

// estrategia voraz, para calcular la estimación
double calculo_voraz(std::vector<Objeto> const& objetos, double M,Nodo const& X) {
    double hueco = M*2 - (X.peso1 + X.peso2), estimacion = X.beneficio; 
    int i = X.k + 1;
    while (i < objetos.size() && objetos[i].peso <= hueco) {
        // podemos coger el objeto j entero
        hueco -= objetos[i].peso;
        estimacion += objetos[i].valor;
        ++i;
    }
    if (i < objetos.size())
        estimacion += (hueco / objetos[i].peso) * objetos[i].valor;
    return estimacion;
}

// objetos ordenados de mayor a menor valor/peso
void mochila_rp(std::vector<Objeto> const& objetos, double M,std::vector<bool>& sol_mejor, double& beneficio_mejor) {
    int N = objetos.size();
    // se genera la raíz
    Nodo Y;
    Y.sol = std::vector<bool>(N);
    Y.k = -1;
    Y.peso1 = Y.beneficio = 0;
    Y.peso2 = Y.beneficio = 0;
    Y.beneficio_est = calculo_voraz(objetos, M, Y);
    std::priority_queue<Nodo> cola;
    cola.push(Y);
    beneficio_mejor = -1;
        // búsqueda mientras pueda haber algo mejor
        while (!cola.empty() && cola.top().beneficio_est > beneficio_mejor) { 
            Y = cola.top(); cola.pop();  
            Nodo X(Y); 
            ++X.k; 
            // probamos a meter el objeto en la mochila  
            if (Y.peso1 + objetos[X.k].peso <= M) {  
                X.sol[X.k] = true;
                X.peso1 = Y.peso1 + objetos[X.k].peso; 
                X.beneficio = Y.beneficio + objetos[X.k].valor;
                X.beneficio_est = Y.beneficio_est;
                if (X.k == N - 1) {
                    sol_mejor = X.sol; beneficio_mejor = X.beneficio;
                }
                else cola.push(X);
            }
            if (Y.peso2 + objetos[X.k].peso <= M) { 
                X.sol[X.k] = true; 
                X.peso2 = Y.peso2 + objetos[X.k].peso; 
                X.beneficio = Y.beneficio + objetos[X.k].valor; 
                X.beneficio_est = Y.beneficio_est; 
                if (X.k == N - 1) { 
                    sol_mejor = X.sol; beneficio_mejor = X.beneficio; 
                }
                else cola.push(X); 
            }

            X.sol[X.k] = false;
            X.peso1 = Y.peso1; X.beneficio = Y.beneficio;  
            X.peso2 = Y.peso2; 
            X.beneficio_est = calculo_voraz(objetos, M, X); 
            if (X.beneficio_est > beneficio_mejor) { 
                if (X.k == N - 1) {
                    sol_mejor = X.sol; beneficio_mejor = X.beneficio;
                }
                else
                    cola.push(X);
            }
        }
}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada

    int n, m;
    std::cin >> n;
    if (n == 0) {
        return false;
    }
    std::cin >> m;
    std::vector<Objeto> v(n);  
    std::vector<std::vector<std::vector<int>>>dv(m + 1, std::vector<std::vector<int>>(m + 1,std::vector<int>(n,- 1))); 
    for (int i = 0; i < n; i++) {
        std::cin >> v[i].peso; 
        std::cin >> v[i].valor; 
    }
    std::sort(v.begin(), v.end(), comparar);   
    double sol = 0;
    std::vector<bool> sol_mejor;
    mochila_rp(v, m, sol_mejor, sol);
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