// Nombre del alumno Jorge Sáez Salto
// Usuario del Juez MAR2083

#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <cmath>
#include "Matriz.h"

/*
====================================================================
# Algoritmo de Programación Dinámica: El carpintero Ebanisto
====================================================================

Introducción:
Este algoritmo resuelve el problema de calcular el coste minimo sabiendo en que orden hacer los cortes. Dado un vector con las distancias 
a las que hay que hacer los distintos cortes se pide el oden de corte sabiendo que el coste del corte.
Utiliza programación dinámica para optimizar el cálculo de el orden de los cortes de modo que no se rpeitan calculos previamente porcesados..

El algoritmo se basa en el principio de optimalidad de Bellman, que establece que una solución óptima de un problema contiene soluciones óptimas a sus subproblemas. Esto permite descomponer el problema en partes más pequeñas y resolverlo de manera eficiente.

Definición Recursiva:
Sea f(i, j, ...) la función que representa el problema:

                    {  0                                                                         si i > j
 carpintero(i,j) =  {
                    {  min (i<=Z<j)(carpintero(i,Z),carpintero(i,Z) + + 2 * (D[j] - D[i]))       

Tabla de Programación Dinámica:
La siguiente tabla ilustra cómo se llenan los valores para un caso pequeño:

    +----+----+----+----+----+----+----+
    | i/j|  0 |  1 |  2 |  3 |  4 |  5 |
    +----+----+----+----+----+----+----+
    |  5 |    |    |    |  ^ |    |    |
    +----+----+----+----+----+----+----+
    |  4 |    |    |    |  ^ |    |  X |
    +----+----+----+----+----+----+----+
    |  3 |    |    |    |  ^ | X  |    |
    +----+----+----+----+----+----+----+
    |  2 | <  | <  | <  |  O |    |    | O = min (i<=Z<j)(carpintero(i,Z),monedas(Z,j) + 2 * (D[j] - D[i]))
    +----+----+----+----+----+----+----+
    |  1 |    |    | X  |    |    |    |
    +----+----+----+----+----+----+----+
    |  0 |    |  X |    |    |    |    |
    +----+----+----+----+----+----+----+

Donde X representa los valores calculados en cada paso.

Algortimo Iterativo con coste en tiempo de O(n^3) siendo n el numero de tableros

for (int d = 2; d < n; ++d) // recorre diagonales
        for (int i = 0; i < n - d; ++i) { // recorre elementos de diagonal
            int j = i + d;
            matrices[i][j] = 1e9;
            for (int k = i + 1; k < j; ++k) {
                    int temp = matrices[i][k] + matrices[k][j] + 2 * (D[j] - D[i]);
                    if (temp < matrices[i][j]) { // es mejor partir por k
                        matrices[i][j] = temp;
                    }
            }
        }
Coste en espacio: O(n x n) -> Matriz<int> matrices(n, n, 0);

*/

//Algortimo usando tantas posiciones en la matriz como posibles longitudes de tabla (poco optimo en espacio) O(t) siendo t
// el tamaño dle tablero.
int resolver(Matriz<int>& matriz, const int& i, const int& j, std::vector<int> const& v) {
    int sol;
    if (i > j) { 
        return 0;
    }
    if (matriz[i][j] != -1) {
        return matriz[i][j];
    }
    else {
        sol = 1e9; 
        int valor;
        for (int p = 0; p < v.size(); ++p) {    
            if (v[p] >= i && v[p] < j) {
                valor = resolver(matriz, i, v[p], v) + resolver(matriz, v[p] + 1, j, v) + 2 * (j - i + 1);
                if (valor < sol) { sol = valor; } 
            }
        }
        if (sol == 1e9) { sol = 0; }
        matriz[i][j]= sol; 
    }
    return sol;
}

//Usando tantas posiciones como segementos de taba a cortar (mas óptimo en memoria) O(n x n) siendo n el numero de tableros os egementos a cortar.
int resolver_optimo(std::vector<int> const& D) {
    int n = D.size();
    Matriz<int> matrices(n, n, 0);
    for (int d = 2; d < n; ++d) // recorre diagonales
        for (int i = 0; i < n - d; ++i) { // recorre elementos de diagonal
            int j = i + d;
            matrices[i][j] = 1e9;
            for (int k = i + 1; k < j; ++k) {   
                    int temp = matrices[i][k] + matrices[k][j] + 2 * (D[j] - D[i]);  
                    if (temp < matrices[i][j]) { // es mejor partir por k 
                        matrices[i][j] = temp; 
                    }
            }
        }
    return matrices[0][n - 1]; //devlvemos la mejor solucion en el intervalo pedido [0][n - 1]
}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    int L, c;
    std::cin >> L >> c;
    if (L == 0 && c == 0)
        return false;

    std::vector<int> v;

    int elem;
    v.push_back(0);  //metemos la primera posicion como 0 (inicio de la tabla)
    for (int i = 0; i < c; ++i) {
        std::cin >> elem; 
        v.push_back(elem);
    }
    v.push_back(L); //metemos la ultima posicion como L (final de la tabla)
    //Matriz<int> matriz(L + 1,L + 1,-1); 

    //int sol = resolver(matriz, 1, L,v); 
    int sol = resolver_optimo(v);

    // escribir sol
    std::cout << sol << '\n';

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