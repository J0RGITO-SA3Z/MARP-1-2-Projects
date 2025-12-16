#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <unordered_map>
#include <limits>

using namespace std;

// Función para realizar BFS desde un nodo dado
vector<int> bfs(const vector<vector<int>>& graph, int start, int n) {
    vector<int> distance(n, -1); // Distancia inicial a -1 (no visitado)
    queue<int> q;

    q.push(start);
    distance[start] = 0;

    while (!q.empty()) {
        int current = q.front();
        q.pop();

        for (int neighbor : graph[current]) {
            if (distance[neighbor] == -1) { // Si no ha sido visitado
                distance[neighbor] = distance[current] + 1;
                q.push(neighbor);
            }
        }
    }

    return distance;
}

// Función para verificar si el grafo está completamente conectado
bool is_connected(const vector<vector<int>>& graph, int n) {
    vector<int> distances = bfs(graph, 0, n);
    for (int d : distances) {
        if (d == -1) { // Si algún nodo no fue alcanzado
            return false;
        }
    }
    return true;
}

// Función para calcular el diámetro del grafo
int compute_diameter(const vector<vector<int>>& graph, int n) {
    int max_distance = 0;

    for (int i = 0; i < n; ++i) {
        vector<int> distances = bfs(graph, i, n);
        for (int d : distances) {
            if (d != -1) {
                max_distance = max(max_distance, d);
            }
        }
    }

    return max_distance;
}

// Función principal para resolver un caso de prueba
int solve_case(int p, int r, vector<pair<string, string>>& relations) {
    // Construir el grafo como una lista de adyacencia
    unordered_map<string, int> person_to_index;
    vector<vector<int>> graph(p, vector<int>());
    int index = 0;

    for (auto& { a, b } : relations) { 
        if (person_to_index.find(a) == person_to_index.end()) {
            person_to_index[a] = index++;
        }
        if (person_to_index.find(b) == person_to_index.end()) {
            person_to_index[b] = index++;
        }
        int idx_a = person_to_index[a];
        int idx_b = person_to_index[b];
        graph[idx_a].push_back(idx_b);
        graph[idx_b].push_back(idx_a);
    }

    int n = person_to_index.size();

    // Verificar si el grafo está desconectado
    if (!is_connected(graph, n)) {
        return -1; // Indica que está desconectado
    }

    // Calcular el diámetro del grafo
    return compute_diameter(graph, n);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int p, r;
    while (cin >> p >> r && (p || r)) { // Leer casos de prueba
        vector<pair<string, string>> relations(r);
        for (int i = 0; i < r; ++i) {
            cin >> relations[i].first >> relations[i].second;
        }

        int result = solve_case(p, r, relations);
        if (result == -1) {
            cout << "DESCONECTADA\n";
        }
        else {
            cout << result << "\n";
        }
    }

    return 0;
}