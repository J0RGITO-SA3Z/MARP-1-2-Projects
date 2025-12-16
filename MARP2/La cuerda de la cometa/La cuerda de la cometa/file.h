#pragma once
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
  Algoritmo de Floyd-Warshall: Seis grados de separacion
====================================================================

Introducción:

En el problema nos piden calcular la distincia maxima de entre cada par de personas que conoforman un grafo.
El algoritmo de Floyd-Warshall permite encontrar las distancias mínimas entre todos los pares de nodos en un grafo ponderado.
Se basa en el principio de optimalidad de Bellman, el cual establece que cualquier subcamino de un camino más corto también debe ser un camino más corto. Esto permite construir la solución de manera incremental, optimizando distancias progresivamente mediante nodos intermedios.


Definición Matemática:
Sea d[i][j] la distancia mínima entre los nodos i y j.
El algoritmo se define como:

                  { peso de la arista (i, j), si existe una arista directa
    floyd(i,j) =  { infinito, si no hay conexión directa
                  {  min(d[i][j], d[i][k] + d[k][j]), para cada nodo intermedio k


Esta ecuación significa que la distancia mínima entre i y j es la menor entre la distancia directa o la suma de las distancias pasando por un nodo intermedio k.

Justificación del Coste Computacional:
El algoritmo utiliza tres bucles anidados, uno para cada nodo intermedio k y dos más para recorrer la matriz de distancias. Cada actualización de d[i][j] se realiza en tiempo constante O(1), lo que da una complejidad total de O(N^3), donde N es el número de nodos.


*/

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