// Nombre del alumno Jorge Sáez Salto
// Usuario del Juez MAR168
// Grupo 28


#include <iostream>
#include <iomanip>
#include <fstream>
#include <unordered_map>
#include <vector>
#include <queue>

class bandada {
private:
    
    std::priority_queue<int> men;
    std::priority_queue<int, std::vector<int>, std::greater<int>> may;
    int centro;

public:

    bandada(int c) { centro = c; }

    // Coste de la función y justificación
    void insertpar(const int& p1, const int& p2) {//O(logm) en elpeor caso siendo m el maximo entre el numero de pajaros en la cola de los minimos y los maximos
        //Actualizamos el TAD por cada par de pajaros que insertemos
        if (p1 > centro)may.push(p1); //O(logn)siendo n el numero de elementos en mayores //Actualiamos los mayores si p1 es mayor que el centro
        else men.push(p1);   //O(logn) siendo n el numero de elementos en menores         //Actualiamos los menores si p1 es mayor que el centro
        if (p2 > centro) may.push(p2); //O(logn)siendo n el numero de elementos en mayores//Actualiamos los mayores si p2 es mayor que el centro
        else  men.push(p2);//O(logn) siendo n el numero de elementos en menores     //Actualiamos los menores si p2 es mayor que el centro

        if (may.size() > men.size()) {//Si la cola de mayores es mas grande que la de menores, se le quita un elemento para actualizar el centro
            men.push(centro); //O(logn) siendo n el numero de elementos en menores
            centro = may.top(); //O(1) constante
            may.pop(); //O(logn)siendo n el numero de elementos en mayores
        }
        else if (may.size() < men.size()) {//Si la cola de menores es mas grande que la de mayores, se le quita un elemento para actualizar el centro
            may.push(centro);  //O(logn)siendo n el numero de elementos en mayores
            centro = men.top(); //O(1) constante
            men.pop();//O(logn) siendo n el numero de elementos en menores
        }
    }

    int devcentro() { //Devolvemos el centro del grupo de pajaros
        return centro; //O(1) constante
    }

};


// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    int n,p;
    std::cin >> n>> p;
    if (n == 0 && p == 0) {
        return false;
    }

    bandada tad = bandada(n); 
    int p1, p2;
    std::vector<int> sol;
    for (int i = 0; i < p; i++) {
        std::cin >> p1 >> p2;
        tad.insertpar(p1, p2);
        sol.push_back(tad.devcentro()); 
    }

    for (int i = 0; i < sol.size(); i++) {
        std::cout << sol[i] << " ";
    }
    std::cout << '\n';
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
