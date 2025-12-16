// Nombre del alumno Jorge Sáez Salto
// Usuario del Juez MAR2083

#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <algorithm>
#include <unordered_map>
#include "Matriz.h"
#include "EnterosInf.h"


/*
====================================================================
 Algoritmo de Programación Dinámica: 
====================================================================

Introducción:
Este algoritmo resuelve el problema de [Descripción del problema brevemente].
Utiliza programación dinámica para optimizar el cálculo de [Explicación de qué optimiza].

El algoritmo se basa en el principio de optimalidad de Bellman, que establece que una solución óptima de un problema contiene soluciones óptimas a sus subproblemas. Esto permite descomponer el problema en partes más pequeñas y resolverlo de manera eficiente.

Definición Recursiva:
Sea f(i, j, ...) la función que representa el problema:

                    {  0                                                    si j == 0
                    {  +inf                                                 si i == 0 && j != 0
                    {  monedas(i - 1,j)                                     si mi > j
    monedas(i,j) =  {
                    {  min(monedas(i - 1,j),monedas(i - 1,j - mi) + 1)      si mi <= j

Tabla de Programación Dinámica:
La siguiente tabla ilustra cómo se llenan los valores para un caso pequeño:

    +----+----+----+----+----+----+----+
    | i/j|  0 |  1 |  2 |  3 |  4 |  5 |
    +----+----+----+----+----+----+----+
    |  0 |  X |  X |  X |  X |  X |  X |
    +----+----+----+----+----+----+----+
    |  1 |  X |  X |  X |  X |  X |  X |
    +----+----+----+----+----+----+----+
    |  2 |  X |  X |  X |  X |  X |  X |
    +----+----+----+----+----+----+----+
    |  3 |  X |  X |  X |  X |  X |  X |
    +----+----+----+----+----+----+----+
    |  4 |  X |  X |  X |  X |  X |  X |
    +----+----+----+----+----+----+----+
    |  5 |  X |  X |  X |  X |  X |  X |
    +----+----+----+----+----+----+----+

Donde X representa los valores calculados en cada paso.

Reconstrucción de la Solución:
Para obtener la solución óptima a partir de la tabla, se debe realizar un recorrido inverso desde el estado final hacia el inicial, siguiendo las decisiones óptimas almacenadas durante el llenado de la tabla.

Optimización en Memoria:
Si solo necesitamos los valores de las últimas [N] filas o columnas,
podemos reducir el uso de memoria de O(N*M) a O(M) manteniendo solo
las últimas filas necesarias en cada iteración.

*/



/*
====================================================================
# Algoritmo de Programación Dinámica: La cuerda de la cometa
====================================================================

## Introducción:
Este algoritmo resuelve el problema de el cambio de monedas. Dado uno numero limitado de monedas de cada tipo nos piden
encontrar el número minimo de monedas que nos permiten llegar a una cantidad justa j.
Utiliza programación dinámica para optimizar el cálculo de valores previamente procesados, en este caso el pago de un cierta cantidad 
j con moneda de tipo i.

## Definición Recursiva :
Sea monedas(i,j) la función que representa el problema :

                    {  0                                                    si j == 0 
                    {  +inf                                                 si i == 0 && j != 0
                    {  monedas(i - 1,j)                                     si mi > j
    monedas(i,j) =  {  
                    {  min(monedas(i - 1,j),monedas(i - 1,j - mi) + 1)      si mi <= j


    ## Tabla de Programación Dinámica :
    La siguiente tabla ilustra cómo se llenan los valores para un caso pequeño :
    Coste en Memoria O(N*M) siendo N el número de monedas y M el valor a alcanzar). 

    +----+----+----+----+----+----+----+
    | i/j|  0 |  1 |j-mi|....|....|  j |
    +----+----+----+----+----+----+----+
    |  0 |  X |  X |  X |  X |  X |  X |
    +----+----+----+----+----+----+----+
    |  1 |  X |  X | X <|  X |  ^ |  X |
    +----+----+----+----+----+----+----+
    |  2 |  X |  X |  x |  - |  O |  X | O = min(monedas(i - 1,j),monedas(i - 1,j - mi) + 1)
    +----+----+----+----+----+----+----+
    |  3 |    |    |    |    |    |    |
    +----+----+----+----+----+----+----+
    |  4 |    |    |    |    |    |    |
    +----+----+----+----+----+----+----+
    |  5 |    |    |    |    |    |    |
    +----+----+----+----+----+----+----+

        Donde X representa los valores calculados en cada paso.

        ## Optimización en Memoria :
        Si solo necesitamos los valores de las últimas M columnas,
        podemos reducir el uso de memoria de O(N* M) a O(M) manteniendo solo
        la última fila necesaria en cada iteración.

        std::vector<EntInf> monedas(C + 1, Infinito); <---- Un solo vector con el coste + 1. ([0...C] C inclusive)

        for (int i = 1; i <= n; ++i) {
            for (int j = C; j >= M[i - 1]; --j) { <- Recorrido de derecha a izquierda (cada moneda la contamos una vez)
                monedas[j] = std::min(monedas[j], monedas[j - M[i - 1]] + 1);
            }
        }

 */
EntInf devolver_cambio(std::vector<int> const& M, int C) {
    int n = M.size();
    std::vector<EntInf> monedas(C + 1, Infinito); 
    monedas[0] = 0; 
    // calcular la matriz sobre el propio vector
    for (int i = 1; i <= n; ++i) {
        for (int j = C; j >= M[i - 1]; --j) { 
            monedas[j] = std::min(monedas[j], monedas[j - M[i - 1]] + 1);  
        }
    }
    return (monedas[C] == Infinito) ? -1 : monedas[C]; 
}

/*
## Definición Recursiva :
Sea combin(i,j) la función que representa el problema y el valor del numero de combinaciones con cuerdas de 0 a i
para una lonigtud de j :


                    {  combin(i - 1,j)                              si li > j
    combin(i,j) =   {
                    {  combin(i - 1,j) + combin(i - 1,j - mi)       si mi <= j


    ## Tabla de Programación Dinámica :
    La siguiente tabla ilustra cómo se llenan los valores para un caso pequeño :
    Coste en Memoria O(N*M) siendo N el numero de monedas y M la longitud.

    +----+----+----+----+----+----+----+
    | i/j|  0 |  1 |j-mi|....|....|  j |
    +----+----+----+----+----+----+----+
    |  0 |  X |  X |  X |  X |  X |  X |
    +----+----+----+----+----+----+----+
    |  1 |  X |  X | X< |  X |  ^ |  X |
    +----+----+----+----+----+----+----+
    |  2 |  X |  X |  x |  - |  O |  x´| -> O = combin(i - 1,j) + combin(i - 1,j - mi) 
    +----+----+----+----+----+----+----+
    |  3 |    |    |    |    |    |    |
    +----+----+----+----+----+----+----+
    |  4 |    |    |    |    |    |    |
    +----+----+----+----+----+----+----+
    |  5 |    |    |    |    |    |    |
    +----+----+----+----+----+----+----+

        Donde X representa los valores calculados en cada paso.

        ## Optimización en Memoria :
        Si solo necesitamos los valores de las últimas M columnas,
        podemos reducir el uso de memoria de O(N* M) a O(M) manteniendo solo
        la última fila necesaria en cada iteración.

        std::vector<long long int> dp(L + 1, 0); <- optimo en memoria , un unico vector con todas las longitudes

        for (int cuerda : cuerdas) {
            // Iteramos en orden inverso para evitar reutilizar valores recién calculados
            for (int j = L; j >= cuerda; --j) {
                dp[j] += dp[j - cuerda];
            }
        }

 */
long long int contar_combinaciones_distinguibles(std::vector<int> const& cuerdas, int L) {
    // dp[j] representa el número de formas de formar longitud j
    std::vector<long long int> dp(L + 1, 0);
    dp[0] = 1;  // Solo hay una manera de formar longitud 0: no usar ninguna cuerda

    for (int cuerda : cuerdas) {
        // Iteramos en orden inverso para evitar reutilizar valores recién calculados
        for (int j = L; j >= cuerda; --j) {
            dp[j] += dp[j - cuerda];
        }
    }

    return dp[L];
}

//Igual que las monedas minimas pero con el precio
EntInf coste_minimo(std::vector<int> const& M, std::vector<int> const& V, int C) {
    int n = M.size();
    std::vector<EntInf> monedas(C + 1, Infinito);
    monedas[0] = 0;
    // calcular la matriz sobre el propio vector
    for (int i = 1; i <= n; ++i) {
        for (int j = C; j >= M[i - 1]; --j) {
            monedas[j] = std::min(monedas[j], monedas[j - M[i - 1]] + V[i - 1]); 
        }
    }
    return monedas[C];
}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    int N, L;
    std::cin >> N >> L;
    if (!std::cin)
        return false;

    std::vector<int> l; 
    std::vector<int> e; 
    int elem;
    int valor;
    for (int i = 0; i < N; i++) {
        std::cin >> elem; 
        std::cin >> valor;
        l.push_back(elem); 
        e.push_back(valor);
    }

    EntInf sol = devolver_cambio(l,L); 
    long long int sol2 = contar_combinaciones_distinguibles(l, L);
    EntInf sol3 = coste_minimo(l, e, L);

    // escribir sol
    if (sol != -1) {
        std::cout << "SI " << sol2 <<" "<< sol << " " << sol3 << '\n';
    }
    else {
        std::cout << "NO\n";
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


    while (resuelveCaso())
        ;


    // Para restablecer entrada. Comentar para acepta el reto
#ifndef DOMJUDGE // para dejar todo como estaba al principio
    std::cin.rdbuf(cinbuf);
    system("PAUSE");
#endif

    return 0;
}