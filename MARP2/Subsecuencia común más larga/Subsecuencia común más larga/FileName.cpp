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
 Algoritmo de Programación Dinámica: Subsecuencia común más larga
====================================================================

Introducción:
Este algoritmo resuelve el problema de econtrar la subsecuencia de carcateres comun mas larga entre dos cadenas.
.
Utiliza programación dinámica para optimizar el cálculo de encontrar el plaindromo minimo evitando calcular datos ya preprocesados previamente
en este caso evita calcular dos veces la la subsecuencia mas larga entre dos subcadenas s1 y s2 en el intervalo s1[i..n] y s2[j..n] .

El algoritmo se basa en el principio de optimalidad de Bellman, que establece que una solución óptima de un problema contiene soluciones óptimas a sus subproblemas. Esto permite descomponer el problema en partes más pequeñas y resolverlo de manera eficiente.

Definición Recursiva:
Sea subsecuen(i,j) el tmaño del palíndromo mínimo de la cadena "o" desde la posición i hasta j, la función que representa el problema:

                      {  0                                                    si i >= j
    subsecuen(i,j) =  {  subsecuen(i + 1,j + 1) + 1                           si i < j && s1[i] == s2[j]] -> siendo s1 y s2 las cadenas
                      {  max(subsecuen(i + 1,j),subsecuen(i,j + 1))           si i < j

Tabla de Programación Dinámica:
La siguiente tabla ilustra cómo se llenan los valores para un caso pequeño:

    +----+----+----+----+----+----+----+
    | i/j|  0 |  1 |  2 |  3 |  4 |  5 |
    +----+----+----+----+----+----+----+
    |  5 |    |    |    |    |  0 |  1 |
    +----+----+----+----+----+----+----+
    |  4 |    |    |    |  0 |  1 |  X |
    +----+----+----+----+----+----+----+
    |  3 |    |    |  0 |  ^ |  ^ |  X |
    +----+----+----+----+----+----+----+
    |  2 |    |  0 |  1 |  O |  > |  X | O = max(subsecuen(i + 1,j),subsecuen(i,j + 1)) | subsecuen(i + 1,j + 1) + 1
    +----+----+----+----+----+----+----+
    |  1 |  0 |  1 |    |    |    |    |
    +----+----+----+----+----+----+----+
    |  0 |  1 |    |    |    |    |    |
    +----+----+----+----+----+----+----+

Donde X representa los valores calculados en cada paso.

La complejidad en memoria del algortimo es de O(n*m) y en tiempo (rellenar todos los huecos de la matriz) O(n*m) siendo n y m las repsectivas longitudes de ambas cadenas s1 y s2.

Reconstrucción de la Solución:
Para obtener la solución óptima a partir de la tabla, se debe realizar un recorrido inverso desde el estado final hacia el inicial, siguiendo las decisiones óptimas almacenadas durante el llenado de la tabla.
La función reconstruir tiene un coste en tiempo de O(n) en términos de llamadas recursivas, donde n es el tamaño de la cadena.
En momoria no utiliza nada adicional ya que utilizamos la porpia matriz del alogoritmo dinamico para construir la cadena.

Optimización en Memoria:
Si solo necesitamos los valores de las últimas [N] filas o columnas (es decir no reconstrucción),
podemos reducir el uso de memoria de O(N*M) a O(M) manteniendo solo
las últimas filas necesarias en cada iteración.

No es posible optimización con dos bucles (se pide reconstrucción y el minimo entre un valor recien calculado y un valor de una iteracion previa)

*/

int resolver(const std::string& s1, const std::string& s2, Matriz<std::pair<int,char>>& matriz, const int& i, const int& j) {//O(n*m) siendo n y m las repsectivas longitudes de ambas cadenas s1 y s2.
    int sol;
    if (i == s1.length() || j == s2.length()) {
        return 0;
    }
    if (matriz[i][j].first != -1) { //Ahorrramos procesar datos previamnete calculados y guardados en a matriz
        return matriz[i][j].first; 
    }
    else {
        if (s1[i] == s2[j]) { 
            sol = resolver(s1,s2, matriz, i + 1, j + 1) + 1; //Encontrado un acracter en comun avanzamos los dos indices
            matriz[i][j].second = s1[i];
        }
        else {
            int der = resolver(s1, s2, matriz, i + 1, j); //nos quedamos con el maximo de avanzar un indice u otro (es decir el que de
            int izq = resolver(s1, s2, matriz, i, j + 1); //una subsecuencia comun as larga)
            sol = std::max(der, izq);
        }
        matriz[i][j].first = sol; //Guardamos en la matriz dinamica
    }
    return sol;
}


void reconstruir(Matriz<std::pair<int, char>>& matriz, std::string& sol, const int& i, const int& j) {

    if (i == matriz.numfils() || j == matriz.numcols()) {
        return;
    }
    else {
        if (matriz[i][j].second != '\0') { //hay simbolo común, coloco y avanzo las dos posiciones
            sol.push_back(matriz[i][j].second);
            reconstruir(matriz, sol, i + 1, j + 1);
        }
        else if (j + 1 < matriz.numcols() && matriz[i][j].first == matriz[i][j + 1].first) { //no me salgo de la matriz y la solución esta en atriz[i][j + 1]
            reconstruir(matriz, sol, i, j + 1); 
        }
        else if(i + 1 < matriz.numfils()) { //no me salgo de la matriz y la solución esta en atriz[i + 1][j]
            reconstruir(matriz, sol, i + 1, j);
        }
    }
    return;
}


// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    std::string palabra, palabra2;
    std::cin >> palabra >> palabra2;
    if (!std::cin)
        return false;

    Matriz<std::pair<int, char>> matriz(palabra.length(), palabra2.length(), { -1, '\0'});

    int sol = resolver(palabra, palabra2, matriz, 0, 0);
    std::string sol2;
    reconstruir(matriz, sol2, 0, 0); 

    // escribir sol
    std::cout << sol2 << '\n'; 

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