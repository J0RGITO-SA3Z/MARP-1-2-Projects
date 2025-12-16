// Nombre del alumno Jorge Sáez Salto
// Usuario del Juez MAR168
// Grupo 28


#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <queue>


// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    int d, n, o;
    std::cin >> d >> n >> o;
    if (!std::cin)
        return false;

    std::priority_queue<int> nueve; 
    std::priority_queue<int> unomedio; 

    int elem;
    for (int i = 0; i < n; i++) {
        std::cin >> elem; 
        nueve.push(elem);
    }
    for (int i = 0; i < o; i++) {
        std::cin >> elem; 
        unomedio.push(elem); 
    }

    int pilan;
    int pilauno;
    int vuelo = 0;
    std::vector<int> v;
    std::vector<std::pair<int,int>> usadas(d); 

    while (!nueve.empty() && !unomedio.empty()) {
        int i = 0;
        while (i < d && !nueve.empty() && !unomedio.empty()) { 
            pilan = nueve.top();
            nueve.pop();
            pilauno = unomedio.top();
            unomedio.pop();

            if (pilan > pilauno) {
                usadas.push_back({ pilan - pilauno ,0 });
                vuelo += pilauno;
            }
            else if(pilan < pilauno){
                usadas.push_back({ 0,pilauno - pilan }); 
                vuelo += pilan;
            }
            else {
                vuelo += pilan; 
            }
            i++;
        }
        for (int a = 0; a < usadas.size(); a++) { 
            if (usadas[a].first != 0) {
                nueve.push(usadas[a].first);
            }
            if (usadas[a].second != 0) {
                unomedio.push(usadas[a].second); 
            }
        }
        usadas.clear();
        v.push_back(vuelo);
        vuelo = 0;
    }
    // escribir sol
    for (int a = 0; a < v.size(); a++) {
        std::cout << v[a] << " ";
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