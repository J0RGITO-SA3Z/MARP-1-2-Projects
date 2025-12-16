// Nombre del alumno Jorge Sáez Salto
// Usuario del Juez MAR168
// Maraton de cine de Terror


#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <algorithm>

 

typedef struct tPelicula {
    int hora;
    int duracion;

    bool operator<(const tPelicula& other) const {
        if (hora == other.hora) {
            return duracion < other.duracion;
        }
        return hora < other.hora;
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

    std::vector<tPelicula> v(n);
    char c;
    int horas, minutos;
    for (int i = 0; i < v.size(); i++) {
        std::cin >>horas >> c >> minutos >> v[i].duracion;
        v[i].hora = horas * 60 + minutos;
        v[i].duracion += v[i].hora + 10;
    }

    std::sort(v.begin(), v.end());

    int peliculas = 0;
    int inicio, finale,actual = 0; 
    for (int i = 0; i < v.size(); i++) {
        inicio = v[i].hora; 
        finale = v[i].duracion; 
        
        if (actual <= inicio) {
            peliculas++;
            actual = finale; 
        }
        else if (inicio < actual && actual > finale) {
            actual = finale; 
        }
    }


    // escribir sol
    std::cout << peliculas << '\n';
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
