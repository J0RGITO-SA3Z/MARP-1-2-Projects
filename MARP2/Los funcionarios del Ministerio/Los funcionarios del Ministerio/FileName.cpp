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
    std::vector<bool> sol;
    int coste_estimado;
    int tiempo;

    bool operator<(const Nodo& other) const {
        return tiempo > other.tiempo;
    }
};

std::vector<int> estimacion_optimista(std::vector<std::vector<int>> const& tareas) {  
    std::vector<int> est;
    int min = 1e9;
    for (int i = 0; i < tareas.size(); i++) {
        min = 1e9; 
        for (int j = 0; j < tareas.size(); j++) { 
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


void tareas_rp(std::vector<std::vector<int>>const& tareas,std::vector<int>const& est, int& coste_mejor) {
    size_t N = tareas.size(); 
    // se genera la raíz
    Nodo Y;
    Y.sol = std::vector<bool>(N, false); 
    Y.k = -1;
    Y.tiempo = 0;
    Y.coste_estimado = calculo_estimacion(est, Y);
    std::priority_queue<Nodo> cola; 
    cola.push(Y);
    coste_mejor = 1e9; 
        // búsqueda mientras pueda haber algo mejor
        while (!cola.empty() && cola.top().coste_estimado < coste_mejor) { 
            Y = cola.top(); cola.pop();
            if(Y.k == N - 1){
                if (Y.tiempo < coste_mejor) {
                    coste_mejor = Y.tiempo; 
                }
            }
            else {
                for (int i = 0; i < N; i++) {
                    if (!Y.sol[i]) {
                        Nodo X(Y);
                        ++X.k;
                        X.tiempo += tareas[X.k][i];
                        X.sol[i] = true;
                        X.coste_estimado = X.tiempo + calculo_estimacion(est, X); 
                        cola.push(X);
                    }
                }
            }
        }
}


// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    int N;
    std::cin >> N;
    if (N == 0)
        return false;
    std::vector<std::vector<int>> v(N, std::vector<int>(N));

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            std::cin >> v[i][j];
        }
    }
    int coste = 1e9;
    std::vector<int> est = estimacion_optimista(v); 
    tareas_rp(v,est, coste);  
    std::cout << coste << '\n';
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