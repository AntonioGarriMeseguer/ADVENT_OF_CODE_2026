// El dia 1 del calendario de adviento lo hemos resuelto mediante tablas Hash
// Compilación: g++ -std=c++17 day1.cpp -o day1
// ./day1 < input.txt

#include <iostream>
#include <unordered_map>

using namespace std;

int main() {
    unordered_map<long long, int> freq;
    long long id;

    // Guardamos cuantas veces sale cada ID
    while (cin >> id) {
        freq[id]++;
    }

    if (freq.size() < 3) {
        cout << "No hay suficientes IDs distintos" << endl;
        return 1;
    }

    // Nos quedamos con los 3 que mas aparecen
    long long id1 = 0, id2 = 0, id3 = 0;
    int f1 = 0, f2 = 0, f3 = 0;

    for (auto p : freq) {
        long long actual = p.first;
        int veces = p.second;

        if (veces > f1) {
            f3 = f2; id3 = id2;
            f2 = f1; id2 = id1;
            f1 = veces; id1 = actual;
        } else if (veces > f2) {
            f3 = f2; id3 = id2;
            f2 = veces; id2 = actual;
        } else if (veces > f3) {
            f3 = veces; id3 = actual;
        }
    }

    long long res = id1 * id2 * id3;
    cout << res << endl;

    return 0;
}