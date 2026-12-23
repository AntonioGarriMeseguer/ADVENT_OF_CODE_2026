// Día 12: Programación dinámica 

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <array>
using namespace std;

typedef long long ll;
typedef array<array<ll, 4>, 4> Tabla;
const ll INF = 1e18;
enum { N, E, S, O };

map<char, vector<string>> plantilla, sala;
map<pair<char, int>, Tabla> memo;
int k;

Tabla resolver(char tipo, int nivel);

// Caso base
Tabla salaMundana(char tipo) {
    vector<string>& g = sala[tipo];
    int m = g.size();
    int c = m / 2;
    int pr[4] = {0, c, m - 1, c};
    int pc[4] = {c, m - 1, c, 0};
    Tabla t;
    for (int p = 0; p < 4; p++) {
        vector<vector<ll>> d(m, vector<ll>(m, INF));
        d[pr[p]][pc[p]] = 0;
        for (bool cambio = true; cambio;) {              
            cambio = false;
            for (int r = 0; r < m; r++){
                for (int cc = 0; cc < m; cc++) {
                    if (g[r][cc] == '#') {
                        continue;
                    }
                    ll mejor = d[r][cc];
                    if (r > 0){
                        mejor = min(mejor, d[r - 1][cc] + 1);
                    }
                    if (r < m - 1) {
                        mejor = min(mejor, d[r + 1][cc] + 1);
                    }
                    if (cc > 0) {
                        mejor = min(mejor, d[r][cc - 1] + 1);
                    }
                    if (cc < m - 1) {
                        mejor = min(mejor, d[r][cc + 1] + 1);
                    }
                    if (mejor < d[r][cc]) { 
                        d[r][cc] = mejor; 
                        cambio = true; 
                    }
                }
            }
        }
        for (int q = 0; q < 4; q++) {
            t[p][q] = d[pr[q]][pc[q]];
        }
    }
    return t;
}

vector<vector<array<ll, 4>>> recorrerBloque(char tipo, int nivel, const vector<array<int, 3>>& inicio) {
    vector<vector<Tabla>> sub(k, vector<Tabla>(k));
    for (int r = 0; r < k; r++){
        for (int c = 0; c < k; c++) {
            sub[r][c] = resolver(plantilla[tipo][r][c], nivel - 1);
        }
    }

    vector<vector<array<ll, 4>>> d(k, vector<array<ll, 4>>(k, {INF, INF, INF, INF}));
    for (auto& s : inicio) {
        d[s[0]][s[1]][s[2]] = 0;
    }
    for (bool cambio = true; cambio;){
        cambio = false;
        for (int r = 0; r < k; r++){
            for (int c = 0; c < k; c++){
                for (int q = 0; q < 4; q++){
                    ll mejor = d[r][c][q];
                    for (int p = 0; p < 4; p++) {                
                        if (d[r][c][p] < INF && sub[r][c][p][q] < INF){
                            mejor = min(mejor, d[r][c][p] + sub[r][c][p][q]);
                        }
                    if (q == N && r > 0){
                        mejor = min(mejor, d[r - 1][c][S] + 1); 
                    }  
                    if (q == S && r < k - 1){
                        mejor = min(mejor, d[r + 1][c][N] + 1);
                    }
                    if (q == O && c > 0){
                        mejor = min(mejor, d[r][c - 1][E] + 1);
                    }
                    if (q == E && c < k - 1){
                        mejor = min(mejor, d[r][c + 1][O] + 1);
                    }
                    if (mejor < d[r][c][q]) { 
                        d[r][c][q] = mejor; 
                        cambio = true; 
                        }
                    }
                }
            }
        }
    }
    return d;
}

Tabla resolver(char tipo, int nivel) {
    if (nivel == 0) {
        return salaMundana(tipo);
    }
    if (memo.count({tipo, nivel})) {
        return memo[{tipo, nivel}];  
    }     
    int c = k / 2;
    
    array<int, 3> puerta[4] = {{0, c, N}, {c, k - 1, E}, {k - 1, c, S}, {c, 0, O}};
    Tabla t;
    for (int p = 0; p < 4; p++) {
        auto d = recorrerBloque(tipo, nivel, {puerta[p]});
        for (int q = 0; q < 4; q++) {
            t[p][q] = d[puerta[q][0]][puerta[q][1]][puerta[q][2]];
        }
    }
    return memo[{tipo, nivel}] = t;
}

int main(int argc, char* argv[]) {
    ifstream in(argc > 1 ? argv[1] : "input.txt");
    int expansiones = argc > 2 ? atoi(argv[2]) : 8;

    string linea;
    while (in >> linea) {
        if (linea != "Room") {
            continue;
        }
        in >> linea;
        char nombre = linea[1];
        vector<string> a, b;
        in >> linea; a.push_back(linea); k = linea.size();
        for (int i = 1; i < k; i++) { 
            in >> linea; a.push_back(linea); 
        }
        for (int i = 0; i < k; i++) { 
            in >> linea; b.push_back(linea); 
        }
        plantilla[nombre] = a; 
        sala[nombre] = b;
    }

    
    vector<array<int, 3>> inicio;
    for (int r = 0; r < k; r++) {
        inicio.push_back({r, 0, O});
    }
    auto d = recorrerBloque('T', expansiones + 1, inicio);
    ll mejor = INF;
    for (int r = 0; r < k; r++) {
        mejor = min(mejor, d[r][k - 1][E]);
    }
    cout << "Parte 1: " << mejor << endl;
}
