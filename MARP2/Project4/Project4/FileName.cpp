#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

void backtrack(int k, vector<int>& assignment, int current_pairs, vector<bool>& tables_used, int& max_pairs, const vector<vector<double>>& distances, const vector<vector<bool>>& friends, const vector<int>& remaining_pairs) {
    if (k == assignment.size()) {
        if (current_pairs > max_pairs) {
            max_pairs = current_pairs;
        }
        return;
    }

    // Prune if even the best possible outcome here can't exceed current max
    if (current_pairs + remaining_pairs[k] <= max_pairs) {
        return;
    }

    for (int table = 0; table < distances.size(); ++table) {
        if (!tables_used[table]) {
            // Check constraints with previous assignments
            bool valid = true;
            int new_pairs = 0;
            for (int prev_diner = 0; prev_diner < k; ++prev_diner) {
                int prev_table = assignment[prev_diner];
                double distance = distances[prev_table][table];
                if (!friends[k][prev_diner]) {
                    if (distance < 2.0) {
                        valid = false;
                        break;
                    }
                }
                else {
                    if (distance < 2.0) {
                        new_pairs++;
                    }
                }
            }
            if (!valid) continue;

            // Check upper bound after this assignment
            int upper_bound = current_pairs + new_pairs + remaining_pairs[k + 1];
            if (upper_bound <= max_pairs) {
                continue;
            }

            // Proceed with this assignment
            assignment[k] = table;
            tables_used[table] = true;
            backtrack(k + 1, assignment, current_pairs + new_pairs, tables_used, max_pairs, distances, friends, remaining_pairs);
            assignment[k] = -1;
            tables_used[table] = false;
        }
    }
}

void resuelveCaso() {
    int n, m;
    cin >> n >> m;

    vector<vector<double>> distances(n, vector<double>(n));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            cin >> distances[i][j];
        }
    }

    vector<vector<bool>> friends(m, vector<bool>(m));
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < m; ++j) {
            int val;
            cin >> val;
            friends[i][j] = (val == 1);
        }
    }

    vector<int> remaining_pairs(m + 1, 0);
    for (int k = 0; k < m; ++k) {
        int count = 0;
        for (int i = k; i < m; ++i) {
            for (int j = i + 1; j < m; ++j) {
                if (friends[i][j]) {
                    count++;
                }
            }
        }
        remaining_pairs[k] = count;
    }
    remaining_pairs[m] = 0;

    vector<int> assignment(m, -1);
    vector<bool> tables_used(n, false);
    int max_pairs = -1;

    backtrack(0, assignment, 0, tables_used, max_pairs, distances, friends, remaining_pairs);

    if (max_pairs == -1) {
        cout << "CANCELA" << endl;
    }
    else {
        cout << "PAREJAS " << max_pairs << endl;
    }
}

int main() {
#ifndef DOMJUDGE
    ifstream in("datos.txt");
    cin.rdbuf(in.rdbuf());
#endif

    int numCasos;
    cin >> numCasos;
    for (int i = 0; i < numCasos; ++i) {
        resuelveCaso();
    }

#ifndef DOMJUDGE
    cin.rdbuf(cin.rdbuf());
#endif
    return 0;
}