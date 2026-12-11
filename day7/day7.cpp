// Dia 7 - DFS con HashTable e Input.h
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include "HashTable.h"
#include "Input.h"

using namespace std;

struct Nodo {
    string tipo; // "fijo", "mover", "medio"
    long long dx = 0, dy = 0;
    string a, b;
    bool hecho = false;
    long long x = 0, y = 0;
};

long long getNum(const string& s, int pos) {
    int coma = s.find(',', pos);
    if (pos == 0) return stoll(s.substr(0, coma));
    return stoll(s.substr(coma + 1));
}

pair<long long, long long> calc(const string& nombre, HashTable<Nodo>& nodos) {
    Nodo n = nodos.search(nombre);
    if (n.hecho) return {n.x, n.y};

    long long rx = 0, ry = 0;
    if (n.tipo == "fijo") {
        rx = n.dx;
        ry = n.dy;
    } else if (n.tipo == "mover") {
        auto p = calc(n.a, nodos);
        rx = p.first + n.dx;
        ry = p.second + n.dy;
    } else if (n.tipo == "medio") {
        auto p1 = calc(n.a, nodos);
        auto p2 = calc(n.b, nodos);
        rx = (p1.first + p2.first) / 2;
        ry = (p1.second + p2.second) / 2;
    }

    n.hecho = true;
    n.x = rx;
    n.y = ry;
    nodos.remove(nombre);
    nodos.insert(nombre, n);
    return {rx, ry};
}

int main(int argc, char* argv[]) {
    ifstream in;
    string ruta = (argc > 1) ? argv[1] : "";
    if (!openInput(in, ruta, argv[0])) return 1;

    HashTable<Nodo> nodos(2003);
    string w1, w2, w3, w4, w5, w6;

    while (in >> w1 >> w2 >> w3) {
        Nodo n;
        if (w3 == "at") {
            in >> w4;
            n.tipo = "fijo";
            n.dx = getNum(w4, 0);
            n.dy = getNum(w4, 1);
        } else if (w3 == "between") {
            in >> w4 >> w5 >> w6;
            n.tipo = "medio";
            n.a = w4;
            n.b = w6;
        } else {
            in >> w4 >> w5;
            n.tipo = "mover";
            n.dx = getNum(w3, 0);
            n.dy = getNum(w3, 1);
            n.a = w5;
        }
        nodos.insert(w1, n);
    }

    auto res = calc("SHOVEL", nodos);
    cout << res.first << "," << res.second << endl;
    return 0;
}