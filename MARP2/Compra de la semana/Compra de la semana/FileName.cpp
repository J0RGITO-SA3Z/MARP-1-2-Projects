// Nombre del alumno Jorge Sáez Salto
// Usuario del Juez MAR2083

#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <algorithm>
#include <queue>

//Estructura para definir los parametros de un nodo
//en el árbol de exploración.
struct Nodo {
    int k;
    std::vector<int> comprados; 
    int coste_estimado;
    int coste;
    int max_supermercado;

    bool operator<(const Nodo& other) const {
        return coste_estimado > other.coste_estimado;
    }
};

std::vector<int> estimacion_optimista(std::vector<std::vector<int>> const& tareas, const int& supermercados) {
    std::vector<int> est;
    int min = 1e9;
    for (int i = 0; i < tareas.size(); i++) {
        min = 1e9;
        for (int j = 0; j < supermercados; j++) { 
            if (tareas[i][j] < min) { 
                min = tareas[i][j]; 
            }
        }
        est.push_back(min);
    }
    return est;
}

int calculo_estimacion(const std::vector<int>& est, const Nodo& Y) {
    int sum = 0;
    for (int i = Y.k + 1; i < est.size(); i++) {
        sum += est[i];
    }
    return sum;
}


void tareas_rp(std::vector<std::vector<int>>const& precio, std::vector<int>const& est, int& calidad_mejor, const int& supermercados){
    size_t N = precio.size();
    int max_supermercado = -1;
    // se genera la raíz
    Nodo Y; 
    Y.comprados = std::vector<int>(supermercados, 0); 
    Y.max_supermercado = 0; 
    Y.k = -1;
    Y.coste = 0; 

    Y.coste_estimado = calculo_estimacion(est, Y);
    std::priority_queue<Nodo> cola;
    cola.push(Y);
    calidad_mejor = 1e9;
    // búsqueda mientras pueda haber algo mejor
    while (!cola.empty() && cola.top().coste_estimado < calidad_mejor) {
        Y = cola.top(); cola.pop();
        if (Y.k == N - 1) { 
            if (Y.coste < calidad_mejor) {
                calidad_mejor = Y.coste;
                max_supermercado = Y.max_supermercado;
            }
            else if (Y.coste == calidad_mejor && Y.max_supermercado < max_supermercado) { 
                max_supermercado = Y.max_supermercado;  
            }
        }
        else {

            for (int i = 0; i < supermercados; i++) { 
                if (Y.comprados[i] < 3) { 
                    Nodo X(Y);
                    ++X.k;
                    X.coste += precio[X.k][i];
                    X.comprados[i]++;
                    X.coste_estimado = X.coste + calculo_estimacion(est, X);
                    if (X.comprados[i] > X.max_supermercado) { X.max_supermercado = X.comprados[i]; }
                    cola.push(X);
                }
            }
        }
    }
}


// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
void resuelveCaso() {
    // leer los datos de la entrada

    int n, m;
    std::cin >> n >> m;

    std::vector<std::vector<int>> v(m, std::vector<int>(n));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            std::cin >> v[j][i];
        }
    }

    int coste = 1e9;
    std::vector<int> est = estimacion_optimista(v,n);
    tareas_rp(v, est, coste, n); 

    if (m > 3*n) { 
        std::cout << "Sin solucion factible" << '\n';
    }
    else {
        std::cout << coste << '\n';
    }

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