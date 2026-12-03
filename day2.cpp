#include <iostream>
#include <unordered_map>
using namespace std;

int main() {

    // Tabla Hash
    unordered_map<char, int> pos = {
        {'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}
    };

    int actual = 0; // el robot empieza en rojo
    long long total = 0;     
    char c;

    while (cin >> c) {       
        auto it = pos.find(c);
        if (it == pos.end()) continue;

        int destino = it->second;
        int dist = ((destino - actual) % 6 + 6) % 6; // distancia hacia adelante
        if (dist == 0) dist = 6; // mismo color: vuelta completa

        total += dist;
        actual = destino;
    }

    cout << total << endl;
    return 0;
}