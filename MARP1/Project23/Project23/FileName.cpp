//Petroleros hundidos
//JORGE SAEZ SALTO 
//GRUPO 28

#include <iostream>
#include <vector>
#include <iomanip>
#include <fstream>

//Usamos la clase dada en el campus de Conjuntos disjuntos para tener el recuento de compoenntes (manchas negras) y sus respectivos tamaños.
class ConjuntosDisjuntos {
protected:
    int ncjtos; // número de conjuntos disjuntos
    mutable std::vector<int> p; // enlace al padre
    std::vector<int> tam; // tamaño de los árboles
public:
    // partición unitaria de N elementos
    ConjuntosDisjuntos(int N) : ncjtos(N), p(N), tam(N, 1) {
        for (int i = 0; i < N; ++i)
            p[i] = i;
    }

    void unir(int a, int b) {
        int i = buscar(a);
        int j = buscar(b);
        if (i == j) return;
        if (tam[i] >= tam[j]) { // i es la raíz del árbol más grande
            tam[i] += tam[j]; p[j] = i;
        }
        else {
            tam[j] += tam[i]; p[i] = j;
        }
        --ncjtos;
    }

    int buscar(int a) const {
        if (p.at(a) == a) // es una raíz
            return a;
        else
            return p[a] = buscar(p[a]);
    }

    bool unidos(int a, int b) const {
        return buscar(a) == buscar(b);
    }
    int cardinal(int a) const {
        return tam[buscar(a)];
    }
    int num_cjtos() const {
        return ncjtos;
    }
};


//Clase que trata el problema, mapa de coridenadas, gestiona el "grafo", la busqueda de manchas y componentes conectadas adyacentes.
class Calculo {

    // Atributos privados:
    std::vector<std::vector<char>> mapa;           // Mapa 2D que representa el área con manchas negras ('#') y espacios vacíos ('-').
    std::vector<std::vector<bool>> visited;        // Matriz de booleanos para llevar un registro de celdas ya visitadas.
    ConjuntosDisjuntos cd;                         // Estructura de conjuntos disjuntos para gestionar las componentes conectadas.
    int df[8] = { 1, 0, -1, 0, 1, -1, 1, -1 };     // Desplazamientos en filas para los 8 posibles movimientos (incluyendo diagonales).
    int dc[8] = { 0, 1, 0, -1, 1, -1, -1, 1 };     // Desplazamientos en columnas para los 8 posibles movimientos (incluyendo diagonales).
    int F, C;                                      // Dimensiones del mapa (F = filas, C = columnas).

public:

    // Constructor que inicializa la clase con un mapa de dimensiones f x c.
    Calculo(int f, int c) : cd(f* c) {
        mapa = std::vector<std::vector<char>>(f, std::vector<char>(c));
        visited = std::vector<std::vector<bool>>(f, std::vector<bool>(c, false));
        F = f;
        C = c;
    }

    // Inserta un elemento en la posición (i, j) del mapa.
    void insert(int i, int j, char elem) {
        mapa[i][j] = elem;
    }

    // Verifica si las coordenadas (a, b) están dentro de los límites del mapa.
    bool ok(const int& a, const int& b) {
        return a < F && a >= 0 && b < C && b >= 0;
    }

    // Une dos celdas (a, b) y (c, d) en el conjunto disjunto si son adyacentes.
    void unirc(const int& a, const int& b, const int& c, const int& d) {
        cd.unir(a * C + b, c * C + d); 
    }

    // Devuelve el tamaño del conjunto al que pertenece la celda (a, b).
    int cardinalc(const int& a, const int& b) {
        return cd.cardinal(a * C + b); 
    }

    // Algoritmo DFS para explorar manchas negras ('#') conectadas en el mapa.
    int dfs(const int& a, const int& b) {
        visited[a][b] = true;  // Marca la celda actual como visitada.
        int na, nb;
        int sol = 1;           // Cuenta el tamaño de la componente conectada.

        // Explora las 8 posibles direcciones (incluyendo diagonales).
        for (int k = 0; k < 8; k++) {
            na = a + df[k];
            nb = b + dc[k];

            // Si la nueva celda (na, nb) es válida, no ha sido visitada y contiene '#', la procesamos.
            if (ok(na, nb) && !visited[na][nb] && mapa[na][nb] == '#') {
                unirc(a, b, na, nb);  // Une la celda actual con la adyacente en los conjuntos disjuntos.
                sol += dfs(na, nb);   // Realiza DFS recursivamente y acumula el tamaño de la componente.
            }
        }
        return sol;  // Retorna el tamaño total de la mayor componente conectada.
    }

    // Añade una nueva mancha negra en (a, b) y une con sus vecinos si también son manchas negras.
    void anadir(const int& a, const int& b) {
        visited[a][b] = true; // Marca la celda como visitada.
        int na, nb;

        // Explora las 8 direcciones alrededor de la nueva mancha para unir componentes conectadas.
        for (int k = 0; k < 8; k++) {
            na = a + df[k];
            nb = b + dc[k];

            // Si la celda adyacente es válida y contiene una mancha negra, une los conjuntos.
            if (ok(na, nb) && mapa[na][nb] == '#') {
                unirc(a, b, na, nb);
            }
        }
    }

    // Resuelve el problema, encontrando el tamaño de la mayor componente conectada.
    int resolver() {
        int max = 0;   // Tamaño máximo de componente conectada encontrada.
        int cont = 0;  // Contador de componentes conectadas.
        int elem;

        // Recorre todo el mapa para identificar componentes conectadas.
        for (int x = 0; x < F; x++) {
            for (int y = 0; y < C; y++) {
                char l = mapa[x][y];

                // Si encontramos una mancha negra no visitada, iniciamos una búsqueda DFS.
                if (l == '#' && !visited[x][y]) {
                    elem = dfs(x, y);   // Tamaño de la componente conectada actual.

                    // Actualiza el tamaño máximo si la componente actual es mayor.
                    if (elem > max) {
                        max = elem;
                    }
                    cont++;  // Incrementa el contador de componentes encontradas.
                }
            }
        }
        return max;  // Retorna el tamaño de la mayor componente conectada.
    }
};



// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // Leer las dimensiones del mapa (p1: filas, p2: columnas).
    int p1, p2;
    std::cin >> p1 >> p2;

    // Si no hay más datos en la entrada (final de archivo), termina el programa.
    if (!std::cin) {
        return false;
    }

    // Inicializamos la clase Calculo con las dimensiones dadas.
    Calculo g(p1, p2);

    // Leer el mapa inicial.
    char elem;
    for (int i = 0; i < p1; i++) {
        for (int j = 0; j < p2; j++) {
            std::cin >> elem;     // Leer cada carácter del mapa.
            g.insert(i, j, elem); // Insertar el carácter en la posición (i, j) del mapa.
        }
    }

    // Resolver el problema inicial para encontrar la mayor componente de manchas negras.
    int sol = g.resolver(); // `sol` almacena el tamaño de la mayor componente conectada de manchas negras.

    // Lista para almacenar el tamaño máximo después de cada adición de nueva mancha.
    std::vector<int> lista;
    lista.push_back(sol); // Guardamos la solución inicial en la lista.

    // Leer el número de nuevas manchas a añadir.
    int c, ele;
    std::cin >> c;

    // Procesar cada nueva mancha negra a añadir.
    for (int i = 0; i < c; i++) {
        // Leer las coordenadas de la nueva mancha negra.
        std::cin >> p1 >> p2;

        // Ajustar las coordenadas para que sean válidas (de 1-based a 0-based).
        p1--;
        p2--;

        // Añadir la nueva mancha negra en el mapa.
        g.insert(p1, p2, '#');

        // Unir la nueva mancha con sus adyacentes si es posible.
        g.anadir(p1, p2);

        // Obtener el tamaño de la componente conectada a la que pertenece la nueva mancha.
        ele = g.cardinalc(p1, p2);

        // Si el tamaño de esta nueva componente es mayor que el máximo anterior, actualizamos `sol`.
        if (ele > sol) {
            sol = ele;
        }

        // Añadir el tamaño máximo actual a la lista.
        lista.push_back(sol);
    }

    // Imprimir todos los resultados almacenados en la lista.
    for (int i = 0; i < lista.size(); i++) {
        std::cout << lista[i] << ' ';
    }

    std::cout << '\n'; // Salto de línea al final de la salida.
    return true; // Indicar que el caso se resolvió correctamente.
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