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
#include <queue>
#include "ConjuntosDisjuntos.h"
#include "GrafoValorado.h"
#include "PriorityQueue.h"

template <typename Valor>
class ARM_Kruskal {
private:
    std::vector<Arista<Valor>> _ARM;
    GrafoValorado<Valor> grafo;
    Valor coste;
public:
    Valor costeARM() const {
        return coste;
    }
    std::vector<Arista<Valor>> const& ARM() const {
        return _ARM;
    }

    GrafoValorado<Valor> ARM_g() {
        return grafo; 
    }

    ARM_Kruskal(GrafoValorado<Valor> const& g) : coste(0), grafo(g.V()) { 
        PriorityQueue<Arista<Valor>> pq(g.aristas()); 
        ConjuntosDisjuntos cjtos(g.V());
        grafo = GrafoValorado<Valor>(g.V());
        while (!pq.empty()) {
            auto a = pq.top(); pq.pop();
            int v = a.uno(), w = a.otro(v);
            if (!cjtos.unidos(v, w)) {
                cjtos.unir(v, w);
                grafo.ponArista(a);
                _ARM.push_back(a); coste += a.valor();
                if (_ARM.size() == g.V() - 1) break;
            }
        }
    }
};

class Calculo {

    // escribe aquí los atributos privados
    GrafoValorado<int> g;

public:

    Calculo(GrafoValorado<int> gr) : g(g.V()) {
        g = gr; 
    }

    void ponArista(int a, int b, int value) {
        Arista<int> arista(a, b, value);
        g.ponArista(arista);
    }

    std::pair<bool,int> bfs(const int& u, const int& d,const int& value) { 
        std::vector<bool> visited(g.V(), false);  // Vector de visitados  
        std::queue<std::pair<int,int>> q;  // Cola para BFS  

        visited[u] = true;  // Marcamos el nodo u como visitado
        q.push({u,0});          // Añadimos el nodo u a la cola
        int coste = 0;
        bool encontrado = false;
        while (!q.empty() && !encontrado) {
            int current = q.front().first;
            int cost = q.front().second; 
            q.pop();
            if (current == d) {
                encontrado = true;
                coste = cost;
            }
            else {
                // Obtenemos todos los nodos adyacentes a cu rrent
                std::vector<Arista<int>> adj = g.ady(current);
                visited[current] = true;
                for (int i = 0; i < adj.size(); ++i) {
                    Arista<int> v = adj[i];
                    if (!visited[v.otro(current)]) {
                        q.push({ v.otro(current), cost + v.valor() });          // Lo añadimos a la cola 
                    }
                }
            }
        }

        return { encontrado,coste };  // Devolvemos el número total de nodos visitados 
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

    GrafoValorado<int> arm = corto.ARM_g(); 
    Calculo c(arm);
    std::pair<int, int> sol;
    int preg;
    std::cin >> preg; 
    for (int i = 0; i < preg; i++) {
        std::cin >> p1 >> p2 >> value;
        p1--; p2--; 
        sol = c.bfs(p1,p2,value); 
        // escribir sol
        if (sol.first) { 
            if (sol.second <= value) { 
                std::cout << sol.second << ' ' << "SI\n"; 
            }
            else {
                std::cout << sol.second << ' ' << "NO\n"; 
            }
        }
        else {
            std::cout << "SIN CAMINO\n"; 
        }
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
