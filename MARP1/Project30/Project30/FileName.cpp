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
    Problem() {

    }

    std::pair<bool, int> resolver(const int& c, const int& f, const int& n) {

        std::vector<std::pair<int, int>> v; //first final  y seconf inicio

        int ini, fin;
        for (int i = 0; i < n; i++) {
            std::cin >> ini;
            std::cin >> fin;
            v.push_back({ ini,fin });
        }

        std::sort(v.begin(), v.end());
        std::stack<std::pair<int, int>> pila;

        int i = 0;
        int conect = c;
        int cont = 0;
        bool conseguido = false;
        bool imposible = false;

        while (!conseguido && !imposible && i < v.size()) {

            if (v[i].first > conect && !pila.empty()) {

                if (pila.top().first <= conect && pila.top().second > conect) {
                    cont++;
                    conect = pila.top().second;
                    pila.pop();
                }

                else {
                    imposible = true;
                }
            }

            if (conect >= f) {
                conseguido = true;
            }

            if (v[i].first <= conect && !conseguido) {

                if (pila.empty() || v[i].second > pila.top().second)
                    pila.push(v[i]);
            }

            i++;
        }

        if (!pila.empty() && !conseguido) {
            if (pila.top().first <= conect && pila.top().second > conect) {
                cont++;
                conect = pila.top().second;
                pila.pop();
            }

            else {
                imposible = true;
            }
        }

        if (conect < f) {
            imposible = true;
        }

        return { !imposible ,  cont };
    }

};

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    int c, f, n;
    std::cin >> c >> f >> n;
    if (c == 0 && f == 0 && n == 0)
        return false;

    Problem p;
    std::pair<bool, int> sol = p.resolver(c, f, n);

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
