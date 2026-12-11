#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "HashTable.h"
#include "Input.h"

using namespace std;

int main(int argc, char* argv[]) {
    ifstream in;
    string ruta = (argc > 1) ? argv[1] : "";
    if (!openInput(in, ruta, argv[0])) {
        return 1;
    }

    vector<string> mapa;
    string linea;
    long long cols = 0;

    while (in >> linea) {
        mapa.push_back(linea);
        if ((long long)linea.size() > cols) {
            cols = linea.size();
        }
    }

    int filas = mapa.size();

    // Guardamos las coordenadas de cada arbol en la tabla hash
    HashTable<int> arboles(1009);
    vector<pair<int, int>> lista;

    for (int r = 0; r < filas; r++) {
        for (int c = 0; c < (int)mapa[r].size(); c++) {
            if (mapa[r][c] == '#') {
                string clave = to_string((long long)r * cols + c);
                arboles.insert(clave, 1);
                lista.push_back({r, c});
            }
        }
    }

    long long cuadrados = 0;

    // Tomamos cada arbol como esquina superior izquierda y probamos lados de tamano k
    for (int i = 0; i < (int)lista.size(); i++) {
        int r = lista[i].first;
        int c = lista[i].second;

        for (int k = 1; r + k < filas && c + k < cols; k++) {
            string claveArribaDer = to_string((long long)r * cols + (c + k));
            if (!arboles.contains(claveArribaDer)) continue;

            string claveAbajoIzq = to_string((long long)(r + k) * cols + c);
            string claveAbajoDer = to_string((long long)(r + k) * cols + (c + k));

            if (arboles.contains(claveAbajoIzq) && arboles.contains(claveAbajoDer)) {
                cuadrados++;
            }
        }
    }

    cout << cuadrados << endl;
    return 0;
}