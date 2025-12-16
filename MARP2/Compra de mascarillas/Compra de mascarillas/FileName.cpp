// Nombre del alumno Jorge Sáez Salto
// Usuario del Juez MAR2083

#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <algorithm>
#include <queue>
/*
====================================================================
# Algoritmo de Ramificación y Poda: Compra de mascarillas
====================================================================

Introducción:
En este problema se utiliza la técnica de ramificación y poda
para explorar las distintas formas de asignar empresas de mascarillas a facultades para suplir con la demanda de estas
minimizando el coste bajo la condicion de que un empresa puede dar mascarillas a una sola facultas y una facultad puede
recibir mascarillas de varias empresas.

A continuación, se describen los elementos más importantes del enfoque:

ÁRBOL DE EXPLORACIÓN:

El espacio de soluciones se organiza en forma de árbol. Cada nodo
representa una asignación parcial de facultades a empresas.

Nivel -1       (Raíz)       Ninguna tarea asignada aún
                  |                             
                 /  \  ....  ---------> Asignar facultad
                /    \
               /      \
Nivel 0      N1      N2  . . . 

  └> Y así hasta llegar a Nivel n-1 (última empresa)

ESPACIO DE SOLUCIONES: son todas las posibles configuraciones de compra de mascarillas a las distintas empresas por parte 
de las facultades habiendo soluciones de menor y mayor coste.

CADA NIVEL del árbol corresponde a una empresa (índice `k`)

CADA RAMA representa una decisión de asignación:
    - No asignar una facultad
    - Asignarla a una empresa si se cumplen restricciones

FACTOR DE RAMIFICACIÓN: es de r siendo r el numero de facultades inicial.

COSTE DE LA BUSQUEDA: O(n^r) siendo n el número de empresas y r el número de facultades

------------------------------
DATOS DE CADA NODO:

  - k: Nivel del nodo (empresa que se está evaluando)
  - sol: vector booleano indicando qué facultades ya se han asignado
  - cant: vector con la cantidad de mascarillas necesarias en cada facultad
  - calidad: calidad acumulada hasta el nodo
  - mascarillas: mascarillas totales restantes para comprar (útil en la esimación)
  - coste_estimado: calidad acumulada + estimación optimista del futuro


PRE-CÁLCULOS PARA LA ESTIMACIÓN:

No hay precalculos para la estimacion dado que ya nos dan las compañias ordenadas por precio por mascarilla 
de menor a mayor 


FUNCIÓN DE ESTIMACIÓN OPTIMISTA:

La estimación del nodo Y es la suma del coste de todas las mascarillas restantes en el orden dado de forma que 
estalecemos una cota optimista quitando la restriccion de que una compañia solo puede abastecer a una facultad. por lo que
sabendo el numero de mascarillas simplemnte claculamos el coste avanzando desde el nive (compañia) Y.k + 1 hasta el final teniendo
en cuenta el numeor de mascarillas disponiles para cada una.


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
    std::vector<int> cant;
    int mascarillas; 
    int coste_estimado;
    int calidad;

    bool operator<(const Nodo& other) const {
        return coste_estimado > other.coste_estimado;
    }
};

int calculo_estimacion(std::vector<std::pair<int, int>>const& companies, const Nodo& Y) { 
    int m = Y.mascarillas; 
    int sum = 0;
    int i = Y.k + 1;
    while (i < companies.size() && m > 0) {
        if (m < companies[i].first) {
            sum += m * companies[i].second;
            m = 0;
        }
        else {
            m = m - companies[i].first; 
            sum += companies[i].first * companies[i].second;
        }
        i++;
    }
    if (m > 0) { sum = 1e9; }
    return sum;
}


void tareas_rp(std::vector<std::pair<int, int>>const& companies, std::vector<int>const& est, int& calidad_mejor, std::vector<int>const& facultades) {
    size_t N = companies.size();
    // se genera la raíz
    Nodo Y;
    Y.sol = std::vector<bool>(companies.size(), false); 
    Y.cant = std::vector<int>(facultades); 
    Y.k = -1;
    Y.calidad = 0;
    Y.mascarillas = 0;
    for (int i = 0; i < facultades.size(); i++) { Y.mascarillas += facultades[i]; }
    Y.coste_estimado = calculo_estimacion(companies, Y);
    std::priority_queue<Nodo> cola;
    cola.push(Y);
    calidad_mejor = 1e9;
    // búsqueda mientras pueda haber algo mejor
    while (!cola.empty() && cola.top().coste_estimado < calidad_mejor) {
        Y = cola.top(); cola.pop();
        if (Y.k == companies.size() - 1) { 
            if (Y.calidad < calidad_mejor) {
                calidad_mejor = Y.calidad;
            }
        }
        else {
            Nodo Z(Y);
            ++Z.k;
            Z.coste_estimado = Z.calidad + calculo_estimacion(companies, Z); 
            cola.push(Z);
            for (int i = 0; i < facultades.size(); i++) { 
                if (!Y.sol[i]) {
                    Nodo X(Y);
                    ++X.k;
                    if (X.cant[i] <= companies[X.k].first) { 
                        X.sol[i] = true;
                        X.calidad += companies[X.k].second * X.cant[i];
                        X.mascarillas = X.mascarillas - X.cant[i]; 
                        X.cant[i] = 0; 
                    }
                    else {
                        X.calidad += companies[X.k].first * companies[X.k].second; 
                        X.cant[i] = X.cant[i] - companies[X.k].first;
                        X.mascarillas = X.mascarillas - companies[X.k].first; 
                    }
                    X.coste_estimado = X.calidad + calculo_estimacion(companies, X);
                    if(X.coste_estimado != 1e9){ cola.push(X);} 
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
    std::vector<std::pair<int,int>> comp(m); 
    std::vector<int> v(n);
    for (int i = 0; i < n; i++) {
        std::cin >> v[i];
    }
    for (int i = 0; i < m; i++) {
        std::cin >> comp[i].first;  
    }
    for (int i = 0; i < m; i++) { 
        std::cin >> comp[i].second;   
    }
    int coste = 0;
    //std::vector<int> est = estimacion_optimista(v);
    std::vector<int> est; 
    tareas_rp(comp, est, coste, v); 
    if (coste != 1e9) {
        std::cout << coste << '\n';
    }
    else {
        std::cout << "NO" << '\n';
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