#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include <fstream>
using namespace std;

//Definicion del tipo de las baterias

struct bateria {
    //Definicion del tipo de las baterias
    int id; //identificador
    int carga; //carga de la bateria
    //otro/s campo/s
    int capacidad; //capacidad de la ultima recarga de la bateria
    //definicion del operador de comparacion
};
bool operator<(bateria const& a, bateria const& b) {
    return a.carga > b.carga ||
        (a.carga == b.carga && a.id > b.id);
}

bool resuelveCaso() {
    int B;
    cin >> B;
    if (!cin)
        return false;
    //Lee las B baterias y almacenalas en una estructura llamada baterias
    //priority_queue que guarda las baterias ordenandolas de menor a mayor carga
    priority_queue<bateria> baterias;
    int a;
    for (int i = 0; i < B; i++) {
        cin >> a;
        baterias.push({ i + 1, a , a });
    }

    //Lee las R baterias de repuesto y almacenalas en una estructura llamada repuestos
    //queue que guarda las pilas en reserva con orden de llegada
    int R;
    queue<bateria> reservas;
    cin >> R;
    for (int i = 0; i < R; i++) {
        cin >> a;
        reservas.push({ i + B + 1, a , a });
    }

    int Z, T;
    cin >> Z >> T;
    bateria auxBat;
    //Escribe el algoritmo para resover el problema
    //Bucle while el cual procesa todos los datos encontrar la solucion del problema
    //En el peor de los casos el bucle dara T + V vueltas, donde T es el tiempo
    //que indica el problema y V es el numero de pilas que necesita la solucion buscada
    // el coste del push y pop es logV
    //O(T*V)
    //Al inicio del bucle se comprueba que la cola de baterias no sea vacia y que el elemento
    //con menor carga tenga una carga menor o igual al tiempo del fin indicado en el ejercicio
    //luego se analiza el tiempo actual del ejercicio en base a la carga de la primer bateria
    //y si esta puede recibir una recarga, se recarga y se almacena de nuevo en la cola, sino
    //se busca en la cola de baterias de reserva alguna para incluir en la cola de baterias
    //si no hay baterias de reservas simplemente se deja sin rellenar
    while (!baterias.empty() && baterias.top().carga <= T) {
        auxBat = baterias.top();
        baterias.pop();
        if (auxBat.capacidad > Z) {
            auxBat.capacidad -= Z;
            auxBat.carga += auxBat.capacidad;
            baterias.push({ auxBat });
        }
        else {
            if (!reservas.empty()) {
                int tiempoActual = auxBat.carga;
                auxBat = reservas.front();
                reservas.pop();
                auxBat.carga += tiempoActual;
                baterias.push({ auxBat });
            }
        }
    }
    if (baterias.empty())
        cout << "ABANDONEN INMEDIATAMENTE LA BASE\n";
    else {
        if (baterias.size() == B)
            cout << "CORRECTO\n";
        else
            cout << "FALLO EN EL SISTEMA\n";

        //Imprimir las baterias
        bateria bat;
        while (!baterias.empty()) {
            bat = baterias.top();
            baterias.pop();
            cout << bat.id << " " << bat.carga << '\n';
        }

    }
    //Analiza el coste de forma justificada

    cout << "---\n";
    return true;
}



int main() {

    // ajuste para que cin extraiga directamente de un fichero
#ifndef DOMJUDGE
    std::ifstream in("casos.txt");
    auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif

    while (resuelveCaso());

    // restablecimiento de cin
#ifndef DOMJUDGE
    std::cin.rdbuf(cinbuf);
    system("pause");
#endif
    return 0;
}