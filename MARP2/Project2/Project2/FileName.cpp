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
    int coste_estimado;
    int coste;
    int espacio[2];  // En vez de vector, usamos un array fijo para reducir memoria
    bool operator<(const Nodo& other) const {
        return coste_estimado < other.coste_estimado;
    }
};

struct tCancion {
    int calidad;
    int duracion;
    bool operator<(const tCancion& other) const {
        return ((double)calidad / duracion) < ((double)other.calidad / other.duracion);
    }
};

// Cogemos la cancion con mejor porporcion y lo cogemos cmo unidad de referencia para la estimación (en cada nodo multiplicaremos la mejor
//proporcion por el espacio restando usandolo asi de cota optimista (.... si cogiendo la mejor proporcion y el espacio fuera
//suficiente seria mejor solucion??? podar/no podar)
double calculo_estimacion(std::vector<tCancion>const& discos, const Nodo& Y, const int& capacity) {
    double max = 0;
    double aux = 0;
    for (size_t i = Y.k + 1; i < discos.size(); i++) {
        aux = (double)discos[i].calidad / discos[i].duracion; // División directamente en double 
        if (aux > max) max = aux;
    }
    return max * (capacity * 2 - (Y.espacio[0] + Y.espacio[1]));
}


void tareas_rp(std::vector<tCancion>const& discos, const int& capacity, int& calidad_mejor) {
    size_t N = discos.size();
    // se genera la raíz
    Nodo Y;
    Y.k = -1;
    Y.coste = 0;
    Y.espacio[0] = Y.espacio[1] = 0;
    Y.coste_estimado = calculo_estimacion(discos, Y, capacity) + 1;
    std::priority_queue<Nodo> cola;
    cola.push(Y);
    calidad_mejor = 0;
    // búsqueda mientras pueda haber algo mejor
    while (!cola.empty() && cola.top().coste_estimado > calidad_mejor) {
        Y = cola.top(); cola.pop();
        if (Y.k == N - 1) {
            if (Y.coste > calidad_mejor) {
                calidad_mejor = Y.coste;
            }
        }
        else {
            if (Y.espacio[0] == Y.espacio[1] && discos[Y.k + 1].duracion + Y.espacio[0] <= capacity) {
                Nodo X(Y);
                ++X.k;
                X.coste += discos[X.k].calidad;
                X.espacio[0] += discos[X.k].duracion;
                X.coste_estimado = X.coste + calculo_estimacion(discos, X, capacity) + 1;
                if (X.coste_estimado > calidad_mejor) {
                    cola.push(X);
                }

            }
            else {
                for (int i = 0; i < 2; i++) { // 0 -> cogemos cara 1, 0 -> cogemos cara 2
                    if (discos[Y.k + 1].duracion + Y.espacio[i] <= capacity) {
                        Nodo X(Y);
                        ++X.k;
                        X.coste += discos[X.k].calidad;
                        X.espacio[i] += discos[X.k].duracion;
                        X.coste_estimado = X.coste + calculo_estimacion(discos, X, capacity) + 1;
                        if (X.coste_estimado > calidad_mejor) { 
                            cola.push(X); 
                        }
                    }
                }
            }
            Nodo X(Y);
            ++X.k;
            X.coste_estimado = X.coste + calculo_estimacion(discos, X, capacity);
            if (X.coste_estimado > calidad_mejor) { 
                cola.push(X); 
            }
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
    std::vector<tCancion> v(n);

    for (int i = 0; i < n; i++) {
        std::cin >> v[i].duracion;
        std::cin >> v[i].calidad;
    }

    std::sort(v.rbegin(), v.rend());
    int coste = 0;
    tareas_rp(v, m, coste);
    std::cout << coste << '\n';
    return true;
}



int main() {
    // Para la entrada por fichero.
    // Comentar para acepta el reto



    while (resuelveCaso())
        ;




    return 0;
}