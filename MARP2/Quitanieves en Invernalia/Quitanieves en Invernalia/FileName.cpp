// Nombre del alumno Jorge Sáez Salto
// Usuario del Juez MAR2083

#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <algorithm>
#include <queue>

/*
======================================================
# Algoritmo de Ramificación y Poda: Quitanieves en Invernalia
======================================================

Introducción:
En este problema se utiliza la técnica de ramificación y poda para explorar las distintas formas de
asignar 

A continuación, se describen los elementos más importantes del enfoque:

ÁRBOL DE EXPLORACIÓN:

El espacio de soluciones se organiza en forma de árbol. Cada nodo
representa .

Nivel -1       (Raíz)       Ninguna tarea asignada aún
                  |
                 /  \  ....  ---------> Camino elegido apra el quitanieves
                /    \
               /      \
Nivel 0      N1      N2  . . .

  > Y así hasta llegar a Nivel n-1 (Quitanieves a asignar)

ESPACIO DE SOLUCIONES: son todas las posibles configuraciones de quitanieves para los posibles caminos y una calidad asignada.

CADA NIVEL del árbol corresponde a una empresa (índice `k`)

CADA RAMA representa una decisión de asignación:
    - No asignar ningun camino
    - Asignar uno d elos caminos disponibles [0...n] (que no este marcado)
    - ... 

FACTOR DE RAMIFICACIÓN: es de r siendo r el numero de caminos inicial.

COSTE DE LA BUSQUEDA: O(n^r) siendo n el número de quitanieves y r el número de caminos

------------------------------
DATOS DE CADA NODO:

  - k: Nivel del nodo (empresa que se está evaluando)
  - sol: vector booleano indicando qué facultades ya se han asignado
  - calidad: calidad acumulada hasta el nodo
  - coste_estimado: calidad acumulada + estimación optimista del futuro
  - operador < para la cola de prioridad

PRE-CÁLCULOS PARA LA ESTIMACIÓN:

Creamos un vector "est" con tantas posiciones como quitanieves de forma que nos quedamos con el maximo de cada fila
d ela mtriz de calidades, es decir para cada quitanieves nos quedamos con la calidad del camino que sea mas alta, sin
importar si dos quitanieves tienen un maximo que corresponde al mismo camino o si el quitanieves excede el tamaño 
maximo del camino(quitamos esta restriccion con obejtivo de encontrar una cota verdaderamente optimista).


FUNCIÓN DE ESTIMACIÓN OPTIMISTA:

La estimación del nodo Y es la suma de las mejores calidades para cada quitanieves de los que quedan por asignar 
es decir desde k+1 hasta n quitanieves sumando para cada uno la mejor calidad de entre todas las posibles.
Para ello hacemos uso de los precalculos sobre la matriz de quitanieves y caminos.


EXPLORACIÓN:

Se usa una cola de prioridad para explorar primero los nodos con menor
estimación (más prometedores). La búsqueda termina cuando no hay ningún
nodo con posibilidad de superar la mejor solución encontrada.

*/


//Estructura para definir los parametros de un nodo
//en el árbol de exploración.
struct Nodo {
    int k;
    std::vector<bool> sol;
    int coste_estimado;
    int calidad;

    bool operator<(const Nodo& other) const {
        return coste_estimado < other.coste_estimado; 
    }
};

std::vector<int> estimacion_optimista(std::vector<std::vector<int>> const& tareas) {
    std::vector<int> est;
    int max = 0;
    for (int i = 0; i < tareas.size(); i++) {
        max = 0; 
        for (int j = 0; j < tareas.size(); j++) {
            if (tareas[i][j] > max) {
                max = tareas[i][j];
            }
        }
        est.push_back(max); 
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


void tareas_rp(std::vector<std::vector<int>>const& tareas, std::vector<int>const& est, int& calidad_mejor, std::vector<int>const& camion, std::vector<int>const& camino) {
    size_t N = tareas.size();
    // se genera la raíz
    Nodo Y;
    Y.sol = std::vector<bool>(camino.size(), false); 
    Y.k = -1;
    Y.calidad = 0;
    Y.coste_estimado = calculo_estimacion(est, Y);
    std::priority_queue<Nodo> cola;
    cola.push(Y);
    calidad_mejor = 0;
    // búsqueda mientras pueda haber algo mejor
    while (!cola.empty() && cola.top().coste_estimado > calidad_mejor) {
        Y = cola.top(); cola.pop();
        if (Y.k == camion.size() - 1) { 
            if (Y.calidad > calidad_mejor) {
                calidad_mejor = Y.calidad; 
            }
        }
        else {

            Nodo Z(Y); 
            ++Z.k;
            Z.coste_estimado = Z.calidad + calculo_estimacion(est, Z); 
            cola.push(Z); 

            for (int i = 0; i < camino.size(); i++) {
                if (!Y.sol[i] && camino[i] >= camion[Y.k + 1]) {
                    Nodo X(Y);
                    ++X.k;
                    X.calidad += tareas[X.k][i];
                    X.sol[i] = true;
                    X.coste_estimado = X.calidad + calculo_estimacion(est, X);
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

    std::vector<std::vector<int>> v(n, std::vector<int>(m));
    std::vector<int> camion(n); 
    std::vector<int> camino(m);


    for (int i = 0; i < n; i++) {
        std::cin >> camion[i];
    }

    for (int i = 0; i < m; i++) { 
        std::cin >> camino[i]; 
    }

    for (int i = 0; i < n; i++) { 
        for (int j = 0; j < m; j++) {
            std::cin >> v[i][j];
        }
    }

    int coste = 0;
    std::vector<int> est = estimacion_optimista(v);
    tareas_rp(v, est, coste, camion, camino); 
    std::cout << coste << '\n';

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