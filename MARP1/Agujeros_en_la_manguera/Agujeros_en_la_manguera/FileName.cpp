//Agujeros en la manguera
//JORGE SAEZ SALTO 
//GRUPO 28


#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>


// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    int n, l;
    std::cin >> n >> l;
    if (!std::cin)
        return false;

    int cubierto = 0;
    int pos;
    int num_parches = 0;
    for (int i = 0; i < n; i++) {
        std::cin >> pos;
        if (cubierto < pos) {
            num_parches++;
            cubierto = pos + l;
        }
    }

    std::cout << num_parches << '\n';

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
/*

Demostración dela lgortimo voraz:

Demostraremos que la solucion voraz es una solucion óptima

Siendo x la solución voraz e Y una solución óptima planteamos:

                        igual
                          ^
 {  Voraz      ->  x1 ..........[Xj].... Xn
 {
 {  Sol optima ->  y1 ..........[Yj].... Yn

 Si Xj == Yj ewentoces en los dos hay parche y no hay contradicción

 Si en Xj hay un parche y en Yj no entonces Yj no seria una solución optima ya que siendo iguales previamente, la voraz encuentra
 donde poner un parche en el primer agujero que no este cubieerto, si Yj deja un agujero sin parche no sería solución por lo que es una CONTRADICCIÓN.

 Si en Xj no hubiera parche pero si en Yj seria siendo un solución optima pero en la voraz 

 V > O seria imosible ya que Y no sería solción -> CONTRADICCIÓN.

 V < O En la voraz hay menos parches ya que no se contempla el solapamiento unicamente se tapana agujeros si no estan ya cubiertos previamente.

*/

