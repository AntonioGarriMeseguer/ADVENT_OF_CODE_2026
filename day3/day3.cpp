#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "HashTable.h"
#include "Input.h"

using namespace std;

int filas = 0;
long long cols = 0;

string clave(long long r, long long c) {
    return to_string(r * cols + c);
}

// Comprueba que (r, c) esta dentro del mapa
bool dentro(long long r, long long c) {
    return r >= 0 && r < filas && c >= 0 && c < cols;
}

int main(int argc, char* argv[]) {
    ifstream in;
    string ruta = (argc > 1) ? argv[1] : "";
    if (!openInput(in, ruta, argv[0])) {
        return 1;
    }

    vector<string> mapa;
    string linea;
    while (in >> linea) {
        mapa.push_back(linea);
        if ((long long)linea.size() > cols) {
            cols = linea.size();
        }
    }
    filas = mapa.size();

    // Guardamos las coordenadas de cada arbol en la tabla hash
    HashTable<int> arboles(10007);
    vector<pair<int, int>> lista;
    for (int r = 0; r < filas; r++) {
        for (int c = 0; c < (int)mapa[r].size(); c++) {
            if (mapa[r][c] == '#') {
                arboles.insert(clave(r, c), 1);
                lista.push_back({r, c});
            }
        }
    }

    // Cada arbol es la esquina superior izquierda y probamos lados de tamano k
    long long cuadrados = 0;
    for (auto& a : lista) {
        int r = a.first, c = a.second;
        for (int k = 1; dentro(r + k, c + k); k++) {
            if (arboles.contains(clave(r, c + k)) &&
                arboles.contains(clave(r + k, c)) &&
                arboles.contains(clave(r + k, c + k))) {
                cuadrados++;
            }
        }
    }
    cout << "Parte 1: " << cuadrados << endl;

    // Cada par de arboles (A, B) es un lado, de manera que girando 90º salen el resto de esquinas. Cada cuadrado sale 4 veces.
    long long rotados = 0;
    for (auto& a : lista) {
        for (auto& b : lista) {
            if (a == b) continue;
            int dr = b.first - a.first, dc = b.second - a.second;
            int rC = b.first - dc, cC = b.second + dr;   // esquina C
            int rD = a.first - dc, cD = a.second + dr;   // esquina D
            if (dentro(rC, cC) && dentro(rD, cD) &&
                arboles.contains(clave(rC, cC)) && arboles.contains(clave(rD, cD))) {
                rotados++;
            }
        }
    }
    cout << "Parte 2: " << rotados / 4 << endl;
    return 0;
}
