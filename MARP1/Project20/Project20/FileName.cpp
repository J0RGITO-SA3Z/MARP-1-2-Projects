//Un nodo muy muy lejano
//JORGE SAEZ SALTO MIGUEL XUCLA HERRERO
//GRUPO 28

#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include <unordered_map>
#include <iomanip>
#include <fstream>

int df[] = { 1,0,-1,0 };
int dc[] = { 0,1,0,-1 };

class Calculo {

    // escribe aquí los atributos privados
    std::vector<std::vector<char>> mapa;
    std::vector<std::vector<bool>> visited;

    int F, C;

public:

    Calculo(int f, int c) { 
        mapa = std::vector<std::vector<char>>(f, std::vector<char>(c)); 
        visited = std::vector<std::vector<bool>>(f, std::vector<bool>(c));
        F = f;
        C = c;
    }

    void insert(int i, int j, char elem) {
        mapa[i][j] = elem;
    }

    bool ok(const int& a, const int& b) {
        return a < F && a >= 0 && b < C && b >= 0; 
    }

    int dfs(const int& a, const int& b) {
        visited[a][b] = true; 
        int na, nb;
        int sol = 1;

        for (int k = 0; k < 4; k++) {
            na = a + df[k]; nb = b + dc[k]; 
            if (ok(na, nb) && !visited[na][nb] && mapa[na][nb] == '#') {
                sol += dfs(na, nb);
            }
        }
        return sol;
    }
  
    std::pair<int, int> resolver() {

        int max = 0;
        int cont = 0;
        int elem;

        for (int x = 0; x < F; x++) { 
            for (int y = 0; y < C; y++) {
                char l = mapa[x][y];
                if (l != '-' && !visited[x][y]) { 
                    elem = dfs(x, y);
                    if (elem > max) {
                        max = elem; 
                    }
                    cont++;
                }
            }
        }
        return { cont,max }; 
    }


};


// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    int p1, p2;
    std::cin >> p1 >> p2;
    if (!std::cin) {
        return false;
    }
    Calculo g(p1,p2); 

    char elem;
    for (int i = 0; i < p1; i++) { 
        for (int j = 0; j < p2; j++) { 
            std::cin >> elem; 
            g.insert(i, j, elem);
        }
    }

    std::pair<int,int> sol = g.resolver(); 
    std::cout << sol.first << " "<< sol.second << '\n'; 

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