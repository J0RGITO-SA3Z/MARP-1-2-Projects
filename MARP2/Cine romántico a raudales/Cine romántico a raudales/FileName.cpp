// Nombre del alumno Jorge Sáez Salto
// Usuario del Juez MAR2083

#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <cmath>
#include <algorithm>

struct t_peli {
    int duracion;
    int inicio;

    bool operator<(const t_peli& other) const {
        if (inicio == other.inicio) {
            return duracion < other.duracion;
        }
        return inicio < other.inicio; 
    }
};

int resolver_optimo(std::vector<t_peli>& v) {
    std::vector<int> dv(1451, 0); 

    for (int i = 0; i < v.size(); ++i) {
        for (int j = 1450; j >= 0; --j) {
            if (j >= v[i].inicio + v[i].duracion + 10) { 
                dv[j] = std::max(dv[j], dv[v[i].inicio] + v[i].duracion); 
            }
        }
    }
    return dv[1450];
}


int resolver(const int& h, const int& p, std::vector<t_peli>& v, std::vector<std::vector<int>>& dv) { 
    int sol;
    if (p == v.size()) {
        return 0;
    }
    if (dv[p][h] != -1) return dv[p][h];
    else {
        if (h > v[p].inicio) {
            sol = resolver(h, p + 1, v, dv);
        }
        else {
            sol = std::max(resolver((v[p].inicio + v[p].duracion + 10), p + 1, v, dv) + v[p].duracion, resolver(h, p + 1, v, dv));
        }
        dv[p][h] = sol;   
    }
    return sol;
}


// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    int n; 
    std::cin >> n;  
    if (n == 0)
        return false;

    std::vector<t_peli> v(n); 

    char c;
    int hora;
    int min;
    int dur;
    for (int i = 0; i < n; ++i) {
        std::cin >> hora;
        std::cin >> c;
        std::cin >> min;
        std::cin >> dur; 
        min = min + hora * 60; 

        v[i].inicio = min; 
        v[i].duracion = dur; 
    }
   
    //Matriz<std::pair<int, char>> matriz(palabra.length(), palabra2.length(), { -1, '\0' });
    std::sort(v.begin(), v.end()); 
    //std::vector<std::vector<int>> dp(n, std::vector<int>(1441, -1)); 
    int sol = resolver_optimo(v);  

    // escribir sol
    std::cout << sol << '\n';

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