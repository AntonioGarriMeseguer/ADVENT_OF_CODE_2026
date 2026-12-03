#include <iostream>
#include <unordered_map>
#include <array>
using namespace std;

int main() {

    // Tabla Hash con el número de apariciones
    unordered_map<long long, int> conteo;
    long long id;
    while (cin >> id) {
        conteo[id]++;
    }

    if (conteo.size() < 3) {
        cerr << "Hay menos de 3 IDs distintos." << endl;
        return 1;
    }

    // Aqui se seleccionan los 3 IDs más comunes
    array<pair<int, long long>, 3> top;  
    top.fill({0, 0});

    for (const auto& [valor, freq] : conteo) {
        int posMin = 0;
        for (int i = 1; i < 3; i++) {
            if (top[i].first < top[posMin].first) posMin = i;
        }
        if (freq > top[posMin].first) {
            top[posMin] = {freq, valor};
        }
    }

    // Se multiplican los 3 IDs más comunes
    long long resultado = top[0].second * top[1].second * top[2].second;
    cout << resultado << endl;

    return 0;
}
