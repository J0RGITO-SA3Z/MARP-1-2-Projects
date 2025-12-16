// Nombre del alumno Jorge Sáez Salto
// Usuario del Juez MAR168
// El alienígena infiltrado


#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <algorithm>
#include <stack>
#include <cmath> 


class Problem {
private:


public:
    // Constructor predeterminado
    Problem(){
       
    }

    std::pair<bool,int> resolver(const int& c, const int& f, const int& n) { 

        std::vector<std::pair<int, int>> v; //first final  y seconf inicio

        int ini, fin; 
        for (int i = 0; i < n; i++) {
            std::cin >> ini; 
            std::cin >> fin;   
            v.push_back({ ini,fin });
        }

        std::sort(v.begin(), v.end());

 
        int numt = 1; 
        int conect = c; 
        int alcance = c;
        bool imposible = v.size() == 0; 


        int i = 0;
        while (!imposible && i < v.size() && conect < f ) {  
            if (v[i].first <= f && v[i].second >= c) {
                if (conect < v[i].first) { imposible = true; } 
                else {
                    if (v[i].first <= alcance && v[i].second > alcance && v[i].second > conect) { 
                        conect = v[i].second;
                    }
                    else if (v[i].first > alcance && v[i].second > conect) {
                        alcance = conect; 
                        conect = v[i].second; 
                        numt++;
                    }
                }
            }
            i++;
        }

        return { !imposible && conect >= f, numt };   
    }

};

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    int c, f ,n; 
    std::cin >> c >> f >> n;
    if (c == 0 && f == 0 && n == 0)
        return false;

    Problem p;
    std::pair<bool,int> sol = p.resolver(c,f,n);

    // escribir sol
    if (sol.first) {
        std::cout << sol.second << '\n';
    }
    else {
        std::cout << "Imposible\n";
    }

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
