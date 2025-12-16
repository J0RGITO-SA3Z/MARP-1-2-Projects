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
 Algoritmo de Programación Dinámica: Aibofobia
====================================================================

Introducción:
Este algoritmo resuelve el problema de enocntrar el palindromo de una plabara cualquiera añadiendo el meor numero de letras posibles
es decir construir el palíndromo mínimo. Se requiere de reconstruir la solucion pedida habiendo multiples soluciones para una misma palabra.
.
Utiliza programación dinámica para optimizar el cálculo de encontrar el plaindromo minimo evitando calcular datos ya preprocesados previamente
en este caso evita calcular dos veces la longitud del plaindromo minimo en un intervalo i,j de una una palabra , guaradando en una matriz los 
los intervaos ya calculados..

El algoritmo se basa en el principio de optimalidad de Bellman, que establece que una solución óptima de un problema contiene soluciones óptimas a sus subproblemas. Esto permite descomponer el problema en partes más pequeñas y resolverlo de manera eficiente.

Definición Recursiva:
Sea aibofobia(i,j) el tmaño del palíndromo mínimo de la cadena "o" desde la posición i hasta j, la función que representa el problema:

                      {  0                                                    si i >= j
    aibofobia(i,j) =  {  aibofobia(i + 1,j - 1)                               si o[i] == o[j] -> siendo o la palabra
                      {  min(aibofobia(i + 1,j),aibofobia(i,j - 1)) + 1       si i < j

Tabla de Programación Dinámica:
La siguiente tabla ilustra cómo se llenan los valores para un caso pequeño:

    +----+----+----+----+----+----+----+
    | i/j|  0 |  1 |  2 |  3 |  4 |  5 |
    +----+----+----+----+----+----+----+
    |  5 |  X |  X |  X |  X |  X |  X |
    +----+----+----+----+----+----+----+
    |  4 |  X |  X |  X |  X |  X |  X |
    +----+----+----+----+----+----+----+
    |  3 |  X |  X |  X |  ^ |  X |  X |
    +----+----+----+----+----+----+----+
    |  2 |  X |  X | <  |  O |    |    | O = min(aibofobia(i + 1,j),aibofobia(i,j - 1)) + 1 | aibofobia(i + 1,j - 1)
    +----+----+----+----+----+----+----+
    |  1 |    |    |    |    |    |    |
    +----+----+----+----+----+----+----+
    |  0 |    |    |    |    |    |    |
    +----+----+----+----+----+----+----+

Donde X representa los valores calculados en cada paso.

La complejidad en memoria del algortimo es de O(n^2) y en tiempo (rellenar todos los huecos de la matriz) O(n^2) siendo n la longitud 
de la cadena.

Reconstrucción de la Solución:
Para obtener la solución óptima a partir de la tabla, se debe realizar un recorrido inverso desde el estado final hacia el inicial, siguiendo las decisiones óptimas almacenadas durante el llenado de la tabla.
La función reconstruir tiene un coste en tiempo de O(n) en términos de llamadas recursivas, donde n es el tamaño de la cadena.
En momoria no utiliza nada adicional ya que utilizamos la porpia matriz del alogoritmo dinamico para construir la cadena.

Optimización en Memoria:
Si solo necesitamos los valores de las últimas [N] filas o columnas (es decir no reconstrucción),
podemos reducir el uso de memoria de O(N*M) a O(M) manteniendo solo
las últimas filas necesarias en cada iteración.

No es posible optimización con dos bucles (se pide el minimo entre un valor recien calculado y un valor de una iteracion previa)
int resolver_optimo(const std::string& o, Matriz<int>& matriz, const int& i, const int& j) {
    int sol;

    std::vector<int> dv(o.size(), 0);
    for (int i = 0; i < dv.size(); i++) { dv[i] = 1; }

    for (int i = o.size() - 1; i >= 0; i--) {
        for (int j = i + 1;j < o.size(); j--) {
            if (o[i] == o[j]) {
                dv[j] =
            }
            else {
                dv[j] =
            }
        }
    }

    return sol;
}

*/
int resolver(const std::string& o, Matriz<int>& matriz, const int& i, const int& j) {
    int sol; 
    if(i >= j){ 
        return 0; 
    }

    if (matriz[i][j] != -1) { 
        return matriz[i][j];
    }
    else {
        if (o[i] == o[j]) {
            sol = resolver(o, matriz, i + 1, j - 1); //son iguales, avanzamos a la siguiente subcadena (no incrementamos tamaño)
        }
        else {
            int der = resolver(o, matriz, i + 1, j); //Calculamos el minimo entre un subcadena y otra -> elegir entre introducir el caracter
            int izq = resolver(o, matriz, i, j - 1); // de la izqueirda  ala derecha o  al contraria dependiendo de que palindromo resultante sea mas corto.
            der++;
            izq++;
            sol = std::min(der, izq);
        }
        matriz[i][j] = sol;
    }
    return sol;
}


void reconstruir(const std::string & o,const Matriz<int> & matriz, std::string& sol, const int& i, const int& j) {

    if (i > j) { return; }
    if (i == j) {
        sol.push_back(o[i]); 
        return;
    }
    else {

        if (o[i] == o[j]) {
            sol.push_back(o[i]); //introducimos la letra al principio y final de la subcadena
            reconstruir(o,matriz,sol,i+1,j-1); 
            sol.push_back(o[i]);
        }
        else if (matriz[i][j] == matriz[i][j - 1] + 1) { 
            sol.push_back(o[j]); //introducimos la letra al principio y final de la subcadena
            reconstruir(o, matriz, sol, i, j - 1); 
            sol.push_back(o[j]); 
        }
        else {
            sol.push_back(o[i]); //introducimos la letra al principio y final de la subcadena
            reconstruir(o, matriz, sol, i + 1, j); 
            sol.push_back(o[i]); 
        }
    }
    return;
}


// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    std::string palabra;
    std::cin >> palabra; 
    if (!std::cin)
        return false;

    Matriz<int> matriz(palabra.length(), palabra.length(), -1); 

    int sol = resolver(palabra,matriz,0, palabra.length() - 1);  
    std::string sol2;
    reconstruir(palabra, matriz, sol2, 0, palabra.length() - 1);

    // escribir sol
    std::cout << sol << " " << sol2 << '\n'; 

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