// Día 10: Grafos
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <queue>
#include <set>
using namespace std;

int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};

struct Region {
    vector<string> mapa;
    vector<pair<int,int>> robots;
};

// La casilla a la que se llega al mover d
pair<int,int> mover(const Region& g, pair<int,int> p, int d) {
    int r = p.first + dr[d], c = p.second + dc[d];
    if (g.mapa[r][c] == '#'){
        return p;
    } 
    return {r, c};
}

// BFS desde un robot hasta el refugio más cercano
long long bfsRefugio(const Region& g, pair<int,int> inicio) {
    set<pair<int,int>> visto = {inicio};
    queue<pair<pair<int,int>, int>> q;
    q.push({inicio, 0});
    while (!q.empty()) {
        auto [p, d] = q.front(); q.pop();
        if (g.mapa[p.first][p.second] == 'S'){
            return d;
        }
        for (int k = 0; k < 4; k++) {
            auto w = mover(g, p, k);
            if (visto.insert(w).second){
                q.push({w, d + 1});
            }
        }
    }
    return -1;
}

// BFS sobre el grafo de estados
long long bfsEstados(const Region& g) {
    typedef vector<pair<int,int>> Estado;
    set<Estado> visto = {g.robots};
    queue<pair<Estado, int>> q;
    q.push({g.robots, 0});
    while (!q.empty()) {
        auto [e, d] = q.front(); q.pop();
        bool todos = true;
        for (auto& p : e) {
            if (g.mapa[p.first][p.second] != 'S'){
                todos = false;
            }
        }
        if (todos){
            return d;
        }
        for (int k = 0; k < 4; k++) {
            Estado sig = e;
            for (auto& p : sig) {
                p = mover(g, p, k);
            }
            if (visto.insert(sig).second) {
                q.push({sig, d + 1});
            }
        }
    }
    return -1;
}

vector<Region> leer(const char* fichero) {
    ifstream in(fichero);
    vector<Region> regiones(1);
    string linea;
    while (getline(in, linea)) {
        if (linea.empty()) { 
            regiones.push_back({}); 
            continue;
        }
        Region& g = regiones.back();
        for (int c = 0; c < (int)linea.size(); c++) {
            if (linea[c] == '@') {
                g.robots.push_back({(int)g.mapa.size(), c});
                linea[c] = '.';
            }
        }
        g.mapa.push_back(linea);
    }
    if (regiones.back().mapa.empty()) {
        regiones.pop_back();
    }
    return regiones;
}

int main(int argc, char* argv[]) {
    vector<Region> regiones = leer(argc > 1 ? argv[1] : "input.txt");
    long long p1 = 1, p2 = 1;
    for (auto& g : regiones) {
        long long suma = 0;
        for (auto& r : g.robots) {
            suma += bfsRefugio(g, r);
        }
        p1 *= suma;
        p2 *= bfsEstados(g);
    }
    cout << "Parte 1: " << p1 << endl;
    cout << "Parte 2: " << p2 << endl;
}
