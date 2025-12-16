
// Nombre del alumno Jorge Sáez Salto
// Usuario del Juez MAR2083

#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <algorithm>
#include <queue>


using namespace std;

struct Cancion {
    int duracion;
    int puntuacion;
    // Ratio para ordenarla (valor/duración)
    double ratio() const {
        return (double)puntuacion / duracion;
    }
};

int N;          // número de canciones
int capA, capB; // capacidades de la cara A y B
vector<Cancion> canciones;
int mejorGlobal;  // mejor puntuación encontrada hasta el momento

// Función para calcular el límite superior (upper bound) a partir de la canción i,
// usando capacidad total restante (sumando ambas caras) y permitiendo tomar fraccionalmente.
double bound(int i, int remA, int remB, int scoreAcum) {
    int capacidadRestante = remA + remB;
    double boundScore = 0.0;
    // recorremos las canciones restantes (ya ordenadas por ratio decreciente)
    for (int j = i; j < N; j++) {
        if (canciones[j].duracion <= capacidadRestante) {
            capacidadRestante -= canciones[j].duracion;
            boundScore += canciones[j].puntuacion;
        }
        else {
            // tomamos la fracción que cabe
            boundScore += canciones[j].ratio() * capacidadRestante;
            break;
        }
    }
    return scoreAcum + boundScore;
}

// Función recursiva de ramificación y poda.
// i: índice actual en el vector de canciones (ordenado por ratio decreciente)
// remA, remB: capacidad restante en cada cara
// scoreAcum: puntuación acumulada hasta el momento.
void dfs(int i, int remA, int remB, int scoreAcum) {
    // Si ya hemos procesado todas las canciones, actualizamos el mejor resultado.
    if (i == N) {
        if (scoreAcum > mejorGlobal)
            mejorGlobal = scoreAcum;
        return;
    }

    // Calculamos el límite superior. Si no supera el mejor global, podamos esta rama.
    double ub = bound(i, remA, remB, scoreAcum);
    if (ub <= mejorGlobal)
        return;

    // Rama 1: Descarta la canción i
    dfs(i + 1, remA, remB, scoreAcum);

    // Rama 2: Si cabe la canción en la cara A, la asignamos allí.
    if (canciones[i].duracion <= remA) {
        dfs(i + 1, remA - canciones[i].duracion, remB, scoreAcum + canciones[i].puntuacion);
    }

    // Rama 3: Si cabe la canción en la cara B, la asignamos allí.
    if (canciones[i].duracion <= remB) {
        dfs(i + 1, remA, remB - canciones[i].duracion, scoreAcum + canciones[i].puntuacion);
    }
}



// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {

    cin >> N;
    if (N == 0)
        return false;

    // Leemos la capacidad de las dos caras.
    // Si la entrada sólo incluye un número para la capacidad, se asume que ambas caras tienen la misma.
    cin >> capA;
    capB = capA;

    canciones.clear();
    canciones.resize(N);
    for (int i = 0; i < N; i++) {
        cin >> canciones[i].duracion >> canciones[i].puntuacion;
    }

    // Ordenamos las canciones de mayor a menor ratio (puntuacion/duracion)
    sort(canciones.begin(), canciones.end(), [](const Cancion& a, const Cancion& b) {
        return a.ratio() > b.ratio();
        });

    mejorGlobal = 0;
    dfs(0, capA, capB, 0);

    cout << mejorGlobal << "\n";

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