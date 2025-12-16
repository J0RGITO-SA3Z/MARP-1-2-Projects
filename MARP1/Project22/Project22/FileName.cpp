//Haciendo trampas en Serpientes y Escaleras
//JORGE SAEZ SALTO 
//GRUPO 28

#include <iostream>
#include <limits>
#include <vector>
#include <algorithm>
#include <queue>
#include <deque>
#include <unordered_map>
#include <iomanip>
#include <fstream>
#include "DigrafoValorado.h"
#include "IndexPQ.h"


template <typename Valor>
class Dijkstra {
public:
    Dijkstra(DigrafoValorado<Valor> const& g, int orig, int k) : origen(orig),
        dist(g.V(), INF), ult(g.V()), pq(g.V()) { 
        dist[origen] = 0; 
        pq.push(origen, 0);
        AristaDirigida<Valor> ar;
        while (!pq.empty()) {
            int v = pq.top().elem; pq.pop();
            if (g.ady(v).size() == 0) {
                for (int i = 1; i <= k && v + i < g.V(); i++) {
                    ar = AristaDirigida<Valor>(v, v + i, 1);
                    relajar(ar); 
                }
            }
            else {
                for (auto a : g.ady(v))
                    relajar(a); 
            }
        }
    }

    bool hayCamino(int v) const { return dist[v] != INF; }
    Valor distancia(int v) const { return dist[v]; }


private:
    const Valor INF = std::numeric_limits<Valor>::max(); 
    int origen;
    std::vector<Valor> dist;
    std::vector<AristaDirigida<Valor>> ult;
    IndexPQ<Valor> pq;
    void relajar(AristaDirigida<Valor> a) {
        int v = a.desde(), w = a.hasta();
        if (dist[w] > dist[v] + a.valor()) {
            dist[w] = dist[v] + a.valor(); ult[w] = a;
            pq.update(w, dist[w]);
        }
    }
};

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    int n, k, s, e;
    std::cin >> n >> k >> s >> e;
    if (n == 0 && k == 0 && e == 0 && s == 0)
        return false;

    DigrafoValorado<int> Dgv(n*n); 
    int p1, p2;
    AristaDirigida<int> ar; 
    for (int i = 0; i < s + e; i++) {
        std::cin >> p1 >> p2;
        p1--; p2--;
        ar = AristaDirigida<int>(p1,p2, 0); 
        Dgv.ponArista(ar);
    }

    Dijkstra<int> corto(Dgv, 0, k); 
    
    int sol = corto.distancia((n * n) - 1);

    // escribir sol
    std::cout << sol << '\n';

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
