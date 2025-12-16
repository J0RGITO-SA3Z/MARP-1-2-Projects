//EC1
//JORGE SAEZ SALTO MIGUEL XUCLA HERRERO
//GRUPO 28

#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include <unordered_map>
#include <iomanip>
#include <fstream>





//Definicion del tipo de las baterias

struct bateria {
    //Definicion del tipo de las baterias
    int id; //identificador
    int carga; //carga de la bateria
    int tiempo;
    //otro/s campo/s
    //definicion del operador de comparacion
    bool operator<(const bateria& other) const {

        if (tiempo == other.tiempo) {
            if (carga == other.carga) {
                return id > other.id;
            }
            return carga > other.carga;
        }

        return tiempo > other.tiempo;
    }
};

bool resuelveCaso() {
    int B;
    std::cin >> B;
    if (!std::cin)
        return false;
    //Lee las B baterias y almacenalas en una estructura llamada baterias
    std::priority_queue<bateria> baterias;
    bateria aux, aux2;
    for (int i = 0; i < B; i++) {
        std::cin >> aux.carga;
        aux.tiempo = aux.carga;
        aux.id = i + 1;
        baterias.push(aux);
    }

    //Lee las R baterias de repuesto y almacenalas en una estructura llamada repuestos
    int R;
    std::cin >> R;
    std::queue<bateria> repuestos;
    for (int i = B; i < R + B; i++) {
        std::cin >> aux.carga;
        aux.tiempo = aux.carga;
        aux.id = i + 1;
        repuestos.push(aux);
    }

    int Z, T;
    std::cin >> Z >> T;

    //Escribe el algoritmo para resover el problema
    while (!baterias.empty() && baterias.top().tiempo <= T) {

        aux = baterias.top(); //sacamos la pila con menor tiempo (la que se vaya a gastar antes)
        baterias.pop(); //quitamos la pila que acabamos de sacar

        if (aux.carga > Z) { //si podemos recargar la pila
            aux.carga -= Z; //actualizamos la carga a lo q se va a recargar
            aux.tiempo += aux.carga; //actualizamos el instante en el q se va a acabar, sumando la nueva carga
            baterias.push(aux); //guardamos la pila con su nueva bateria
        }
        else if (!repuestos.empty()) { //si (no hemos podido recargar la bateria y) quedan repuestos
            aux2 = repuestos.front(); //sacamos la primera pila de repuesto
            aux2.tiempo += aux.tiempo; //actualizamos en q instante se va a acabar
            baterias.push(aux2); //metemos la pila de repuesto en las principales
            repuestos.pop(); //quitamos la pila de los repuestos
        }
    }
    while (!baterias.empty() && baterias.top().tiempo == T) baterias.pop();

    if (baterias.empty())
        std::cout << "ABANDONEN INMEDIATAMENTE LA BASE\n";
    else {
        if (baterias.size() == B)
            std::cout << "CORRECTO\n";
        else
            std::cout << "FALLO EN EL SISTEMA\n";

        //Imprimir las baterias
        while (!baterias.empty()) {
            std::cout << baterias.top().id << ' ' << baterias.top().tiempo << '\n';
            baterias.pop();
        }
    }


    //Analiza el coste de forma justificada

    std::cout << "---\n";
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