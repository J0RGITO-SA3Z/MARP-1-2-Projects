//Repartiendo paquetes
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
#include "DigrafoValorado.h"
#include "PriorityQueue.h"
#include "IndexPQ.h"

template <typename Valor>
class Dijkstra {
public:
    Dijkstra(DigrafoValorado<Valor> const& g, int orig) : origen(orig),
        dist(g.V(), INF), ult(g.V()), pq(g.V()) {
        dist[origen] = 0;
        pq.push(origen, 0); 
        while (!pq.empty()) { 
            int v = pq.top().elem; pq.pop(); 
            for (auto a : g.ady(v))
                relajar(a);
        }
    }
    
    std::pair<Valor,bool> distancia(int dest) { 
        if (dist[dest] < INF) {
            return { dist[dest],true };
        }
        else {
            return { -1,false };
        }
    }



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


class Calculo {

    // escribe aquí los atributos privados
    

public:

    Calculo(){
        
    }

    void ponArista(int a, int b, int value) {
        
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

    DigrafoValorado<int> dgv(n);
    DigrafoValorado<int> inverso_dgv(n);
    int p1, p2, value;
    AristaDirigida<int> ar;
    for (int i = 0; i < k; i++) {
        std::cin >> p1 >> p2 >> value;
        p1--; p2--;
        ar = AristaDirigida<int>(p1, p2, value);
        dgv.ponArista(ar); 
        ar = AristaDirigida<int>(p2, p1, value);
        inverso_dgv.ponArista(ar);  
    }

    int org;
    std::cin >> org;
    org--;
    Dijkstra<int> ida(dgv, org); 
    Dijkstra<int> vuelta(inverso_dgv, org); 

    int preg;
    int dest;
    int coste = 0;
    std::pair<int, bool> par;
    par.second = true;
    std::cin >> preg;
    int i = 0; 
    while(i < preg) {
        std::cin >> dest; 
        dest--; 
        coste += par.first = ida.distancia(dest).first + vuelta.distancia(dest).first; 
        par.second = par.second && ida.distancia(dest).second && vuelta.distancia(dest).second; 
        i++;
    }
    if (par.second) { 
        std::cout << coste << "\n"; 
    }
    else {
        std::cout << "Imposible" << "\n";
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
