// Nombre del alumno Jorge Sáez Salto
// Ordenando a los pacientes en urgencias


#include <iostream>
#include <iomanip>
#include <fstream>
#include <queue>
#include <vector>


typedef struct tIngreso {
    std::string nombre;
    int gravedad;
    int turno;

    bool operator<(const tIngreso& other) const {

        if (gravedad == other.gravedad) {
            return turno > other.turno;
        }

        return gravedad < other.gravedad;
    }

};


// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    int n;
    std::cin >> n;
    if (n == 0)
        return false;
    
    std::priority_queue<tIngreso> cola;
    std::vector<std::string> v;
    tIngreso elem;
    char opt = ' ';
    int t = 0;
    for (int i = 0; i < n; i++) {
        std::cin >> opt; 
        if (opt == 'I') {
            std::cin >> elem.nombre >> elem.gravedad;
            elem.turno = t;
            cola.push(elem); 
            t++;
        }
        else {
            v.push_back(cola.top().nombre); 
            cola.pop();
        }    
    }

    for (int j = 0; j < v.size(); j++) {
        std::cout << v[j] << '\n'; 
    }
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
