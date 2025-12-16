//Haciendo trampas en Serpientes y Escaleras
//JORGE SAEZ SALTO 
//GRUPO 28

#include <iostream>
#include <limits>
#include <vector>
#include <algorithm>
#include <unordered_map>
#include <iomanip>
#include <fstream>
#include <list>
#include "ConjuntosDisjuntos.h"
#include "GrafoValorado.h"
#include "PriorityQueue.h"

template <typename Valor>
class ARM_Kruskal {
private:
    std::vector<Arista<Valor>> _ARM;
    Valor coste;
public:
    Valor costeARM() const {
        return coste;
    }
    std::vector<Arista<Valor>> const& ARM() const {
        return _ARM;
    }

    ARM_Kruskal(GrafoValorado<Valor> const& g) : coste(0) {
        PriorityQueue<Arista<Valor>> pq(g.aristas());   
        ConjuntosDisjuntos cjtos(g.V());
        while (!pq.empty()) {  
            auto a = pq.top(); pq.pop();  
            int v = a.uno(), w = a.otro(v);   
            if (!cjtos.unidos(v, w)) {
                cjtos.unir(v, w);
                _ARM.push_back(a); coste += a.valor();   
                if (_ARM.size() == g.V() - 1) break;
            }
        }
        
        if (cjtos.num_cjtos() > 1) {
            coste = -1;
        }
    }
};

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    int n, k;
    std::cin >> n >> k;
    if (!std::cin) 
        return false;

    GrafoValorado<int> gv(n); 
    int p1, p2, value; 
    Arista<int> ar; 
    for (int i = 0; i < k; i++) { 
        std::cin >> p1 >> p2 >> value; 
        p1--; p2--;
        ar = Arista<int>(p1, p2, value);  
        gv.ponArista(ar); 
    }

    ARM_Kruskal<int> corto(gv);

    int sol = corto.costeARM(); 
    // escribir sol
    if (sol != -1) {
        std::cout << sol << '\n';  
    }
    else {
        std::cout << "No hay puentes suficientes\n";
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
