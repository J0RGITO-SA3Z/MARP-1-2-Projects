//Ordenando Tareas
//JORGE SAEZ SALTO MIGUEL XUCLA HERRERO
//GRUPO 28

#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include <unordered_map>
#include <iomanip>
#include <fstream>
#include "Digrafo.h"

class CicloDirigido {
public:
    CicloDirigido(Digrafo const& g) : visit(g.V(), false), ant(g.V()),
        apilado(g.V(), false), hayciclo(false) {
        for (int v = 0; v < g.V(); ++v)
            if (!visit[v])
                dfs(g, v);
    }
    bool hayCiclo() const { return hayciclo; }

private:
    std::vector<bool> visit; // visit[v] = ¿se ha alcanzado a v en el dfs?
    std::vector<int> ant; // ant[v] = vértice anterior en el camino a v
    std::vector<bool> apilado; // apilado[v] = ¿está el vértice v en la pila?

    bool hayciclo;

    void dfs(Digrafo const& g, int v) {
        apilado[v] = true;
        visit[v] = true;
        for (int w : g.ady(v)) {
            if (hayciclo) // si hemos encontrado un ciclo terminamos
                return;
            if (!visit[w]) { // encontrado un nuevo vértice, seguimos
                ant[w] = v; dfs(g, w);
            }
            else if (apilado[w]) { // hemos detectado un ciclo
                // se recupera retrocediendo
                hayciclo = true;
            }
        }
        apilado[v] = false;
    }
};

class OrdenTopologico {
public:
    // g es DAG

    OrdenTopologico(Digrafo const& g) : visit(g.V(), false) { 

        for (int v = 0; v < g.V(); ++v)
           if (!visit[v]) 
            dfs(g, v); 

    }
    // devuelve la ordenación topológica
    std::deque<int> const& orden() const {
        return _orden;
    }
 
private:
    std::vector<bool> visit;
    std::deque<int> _orden; // ordenación topológica
    void dfs(Digrafo const& g, int v) {
        visit[v] = true;
        for (int w : g.ady(v))
            if (!visit[w]) {
                dfs(g, w);
            }

        _orden.push_front(v);
    }

};


// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    int n,a;
    std::cin >> n;
    if (!std::cin)
        return false;

    std::cin >> a;
    Digrafo g(n);
    int p1, p2; 
    for (int i = 0; i < a; i++) {
        std::cin >> p1 >> p2;
        --p1;
        --p2;
        g.ponArista(p1, p2);
    }


    CicloDirigido cicl(g);

    if (cicl.hayCiclo()) {
        std::cout << "Imposible\n";
    }
    else {

        OrdenTopologico ord(g);
        std::deque<int> sol = ord.orden();

        while (!sol.empty()) {
            std::cout << sol.front() + 1 << ' ';
            sol.pop_front();
        }
        std::cout << '\n';
        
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