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
# Algoritmo de Ramificación y Poda: Come sano
====================================================================

Introducción:
En este problema se utiliza la técnica de ramificación y poda
para explorar las distintas formas de asignar plazas de un restaurante a distintos comensales de forma que
ningun par de comensales no allegados no se sientes a una distancia de almenos 2 metros y que haya el mayor
numero de parejas de comensales allegados que se encunetren a menos de 2 metros.

A continuación, se describen los elementos más importantes del enfoque:

ÁRBOL DE EXPLORACIÓN:

El espacio de soluciones se organiza en forma de árbol. Cada nodo
representa una asignación parcial de facultades a empresas.

Nivel -1       (Raíz)       Ninguna tarea asignada aún
                  |
                 / \  ....  ---------> Asignar plaza al comensal
                /   \
               /     \
Nivel 0      N1      N2  ....

  > Y así hasta llegar a Nivel n-1 (último comensal)

ESPACIO DE SOLUCIONES: son todas las posibles configuraciones de comensales en diferentes asientos en el restaurante

CADA NIVEL del árbol corresponde a un comensal (índice `k`)

CADA RAMA representa una decisión de asignación:
    - Asignarla a una plaza o asiento 0
    ....
    - Asignarla a una plaza o asiento i

FACTOR DE RAMIFICACIÓN: es de r siendo r el numero de plazas inicial.

COSTE DE LA BUSQUEDA: O(n^r) siendo n el número de comensales (niveles) y r el número de plazas (ramas)

------------------------------
DATOS DE CADA NODO:

  - k: Nivel del nodo (empresa que se está evaluando)
  - ocupado: vector con tamaño el numero de plazas y en cada posicion el indice del comensal que esta ahí (-1 si no esta ocupado)
  - calidad: calidad acumulada hasta el nodo
  - coste_estimado: calidad acumulada + estimación optimista del futuro


PRE-CÁLCULOS PARA LA ESTIMACIÓN:

No es necesario hacer precálculos para la solución.


FUNCIÓN DE ESTIMACIÓN:

La estimación del nodo Y es: el numero de parejas que se puede formar teneindo en  cuenta el numeor de parejas
actual y quitando la restriccion de menos de dos metros de cercania y dando por hecho que ninguno es no allegado
de los demas, es decir el numeor maximo de parejas que se podria hacer en condiciones ideales si el resto de
comensales que se sentaran en el restaurante fueran allegados del resto y todos se sentaran cerca de otros
es una cota optimista de la solución para podar el árbol de búsqueda.


EXPLORACIÓN:

Se usa una cola de prioridad para explorar primero los nodos con mayor
estimación (más prometedores). La búsqueda termina cuando no hay ningún
nodo con posibilidad de superar la mejor solución encontrada.

*/
//Estructura para definir los parametros de un nodo
//en el árbol de exploración.
struct Nodo {
    int k;
    std::vector<int> ocupado;
    int coste_estimado;
    int calidad;

    bool operator<(const Nodo& other) const {
        return coste_estimado < other.coste_estimado || (coste_estimado == other.coste_estimado && k < other.k);
    }
};

int calculo_estimacion(std::vector<std::vector<bool>>const& comensales,const Nodo& Y, const int& total_pares, const int& cercanos) {
    int R = comensales.size() - (Y.k + 1);
    // cota segura:
    int cotabase =  
        (R * (R - 1) / 2)   // nuevas entre no sentados
        + (R * (Y.k + 1));          // cruzadas no sentados  sentados 

    return std::min(cotabase + Y.calidad,std::min(cercanos, total_pares));
}

/*int calculo_estimacion2(const std::vector<std::vector<bool>>& comensales, const Nodo& Y, const int& total_pares) {
    return total_pares - Y.calidad; // Solo pares amigos restantes
}*/

std::pair<int, bool> parejas(const int& plaza,
    const std::vector<std::vector<int>>& grafocer,
    const std::vector<std::vector<bool>>& comensales,
    const Nodo& Y) {
    std::pair<int, bool> cal = { 0, false };
    for (int j : grafocer[plaza]) { // Iterar sobre asientos cercanos
        if (Y.ocupado[j] != -1) { // Si el asiento j está ocupado
            int otro = Y.ocupado[j];
            if (!comensales[Y.k][otro]) { // Si no son amigos
                cal.second = true;
                break;
            }
            else {
                cal.first++; // Contar par amigo
            }
        }
    }
    return cal;
}

void tareas_rp(std::vector<std::vector<int>>const& grafocer, std::vector<std::vector<bool>>const& comensales, int& calidad_mejor, const int& total_pares, const int& cercanos) {
    // se genera la raíz
    Nodo Y;
    Y.k = -1;
    Y.calidad = 0;
    Y.ocupado = std::vector<int>(grafocer.size(), -1);
    Y.coste_estimado = calculo_estimacion(comensales, Y,total_pares,cercanos);
    std::priority_queue<Nodo> cola;
    cola.push(Y);
    calidad_mejor = -1;
    // búsqueda mientras pueda haber algo mejor
    while (!cola.empty() && cola.top().coste_estimado > calidad_mejor) {
        Y = cola.top(); cola.pop();
        if (Y.k == comensales.size() - 1) { 
            if (Y.calidad > calidad_mejor) {
                calidad_mejor = Y.calidad;
            }
        }
        else {
            for (int i = 0; i < grafocer.size(); i++) {
                if (Y.ocupado[i] == -1) { 
                    Nodo X(Y); 
                    ++X.k; 
                    std::pair<int, bool> p = parejas(i, grafocer, comensales, X);
                    if (!p.second) {
                        X.calidad += p.first;
                        X.ocupado[i] = X.k;
                        X.coste_estimado = calculo_estimacion(comensales, X,total_pares,cercanos);
                        if (X.coste_estimado > calidad_mejor) {
                            if (X.k == comensales.size() - 1) { calidad_mejor = X.coste_estimado; }
                            cola.push(X);
                        }
                    }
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
    std::vector<std::vector<int>> grafocer(n, std::vector<int>());  
    std::vector<std::vector<bool>> comensales(m, std::vector<bool>(m));
    int cercanos = 0;  
    double elemen; 
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            std::cin >> elemen;  
            if (elemen < 2 && i < j) {  
                grafocer[i].push_back(j);  
                grafocer[j].push_back(i);
                cercanos++; 
            }
        }
    }
    int total_pares = 0; 
    int elem; 
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < m; j++) {
            std::cin >> elem;
            comensales[i][j] = elem;
            if (comensales[i][j] && i>j) { 
                total_pares++; 
            }
        }
    }

    int coste = 0;
    tareas_rp(grafocer, comensales, coste, total_pares, cercanos); 

    if (coste == -1) {
        std::cout << "CANCELA" << '\n';
    }
    else {
        std::cout << "PAREJAS " << coste << '\n';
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