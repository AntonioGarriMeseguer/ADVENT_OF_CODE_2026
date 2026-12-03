#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>
using namespace std;

int main() {

    vector<string> mapa;
    string linea;
    size_t ancho = 0;
    while (cin >> linea) {
        mapa.push_back(linea);
        if (linea.size() > ancho) ancho = linea.size();
    }

    int filas = mapa.size();
    int cols = ancho;

    // Tabla Hash
    unordered_set<long long> arboles;
    vector<pair<int, int>> lista;
    for (int r = 0; r < filas; r++) {
        for (int c = 0; c < (int)mapa[r].size(); c++) {
            if (mapa[r][c] == '#') {
                arboles.insert((long long)r * cols + c);
                lista.push_back({r, c});
            }
        }
    }

    long long cuadrados = 0;

    // El punto de referencia para encontrar el cuadrado de árboles es la esquina superior izquioerda y 
    // a partir de ese punto, se intenta encontrar el cuadrado
    for (const auto& [r, c] : lista) {
        for (int k = 1; r + k < filas && c + k < cols; k++) {
            bool arribaDer = arboles.count((long long)r * cols + (c + k));
            if (!arribaDer) continue;
            bool abajoIzq  = arboles.count((long long)(r + k) * cols + c);
            bool abajoDer  = arboles.count((long long)(r + k) * cols + (c + k));
            if (abajoIzq && abajoDer) cuadrados++;
        }
    }

    cout << cuadrados << endl;
    return 0;
}