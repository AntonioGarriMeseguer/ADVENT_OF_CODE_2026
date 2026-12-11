#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include "HashTable.h"
#include "Input.h"

using namespace std;

struct AristaInstruccion {
    bool sumaAcc;
    long long x;
    bool tieneCond;
    bool menorQue;
    long long y;
};

AristaInstruccion leerInstruccion(const string& linea) {
    AristaInstruccion inst;
    inst.sumaAcc = false;
    inst.x = 0;
    inst.tieneCond = false;
    inst.menorQue = false;
    inst.y = 0;

    stringstream ss(linea);
    string t1, t2, t3, t4, t5;
    ss >> t1 >> t2 >> t3 >> t4 >> t5;

    inst.sumaAcc = (t3 == "acc");
    inst.x = inst.sumaAcc ? stoll(t5) : stoll(t3);

    string kwIf, varCond, opCond;
    long long yVal = 0;
    if (ss >> kwIf >> varCond >> opCond >> yVal) {
        if (kwIf == "if" && varCond == "acc") {
            inst.tieneCond = true;
            inst.menorQue = (opCond == "<");
            inst.y = yVal;
        }
    }

    return inst;
}

long long avanzarGrafo(const vector<AristaInstruccion>& grafo, long long accInicial) {
    long long acc = accInicial;
    int totalNodos = (int)grafo.size();
    HashTable<int> visitados(totalNodos * 2 + 11);

    // Cada nodo i representa la instruccion i y conecta con la instruccion i + 1
    for (int nodo = 0; nodo < totalNodos; nodo++) {
        string clave = to_string(nodo) + "_" + to_string(acc);
        if (!visitados.contains(clave)) {
            visitados.insert(clave, nodo);
        }

        AristaInstruccion arista = grafo[nodo];
        bool seEjecuta = true;

        if (arista.tieneCond) {
            if (arista.menorQue) {
                seEjecuta = (acc < arista.y);
            } else {
                seEjecuta = (acc > arista.y);
            }
        }

        if (seEjecuta) {
            if (arista.sumaAcc) {
                acc = acc + arista.x;
            } else {
                acc = arista.x - acc;
            }
        }
    }

    return acc;
}

int main(int argc, char* argv[]) {
    ifstream in;
    string ruta = (argc > 1) ? argv[1] : "";
    if (!openInput(in, ruta, argv[0])) {
        return 1;
    }

    vector<AristaInstruccion> grafo;
    string linea;

    while (getline(in, linea)) {
        if (!linea.empty() && linea.back() == '\r') {
            linea.pop_back();
        }
        if (linea.empty()) continue;
        grafo.push_back(leerInstruccion(linea));
    }

    long long resultado = avanzarGrafo(grafo, 2026);
    cout << resultado << endl;

    return 0;
}