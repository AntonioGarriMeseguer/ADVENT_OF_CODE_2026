#include <iostream>
#include <fstream>
#include <string>
#include "HashTable.h"
#include "Input.h"

using namespace std;

int main(int argc, char* argv[]) {
    ifstream in;
    string ruta = (argc > 1) ? argv[1] : "";
    if (!openInput(in, ruta, argv[0])) {
        return 1;
    }

    // Posicion de cada color en la secuencia roygbv
    HashTable<int> pos(17);
    pos.insert("r", 0);
    pos.insert("o", 1);
    pos.insert("y", 2);
    pos.insert("g", 3);
    pos.insert("b", 4);
    pos.insert("v", 5);

    int actual = 0; // empieza en 'r'
    long long total = 0;
    char c;

    while (in >> c) {
        string clave(1, c);
        if (!pos.contains(clave)) continue;

        int sig = pos.search(clave);
        int pasos = (sig - actual + 6) % 6;
        if (pasos == 0) {
            pasos = 6;
        }

        total += pasos;
        actual = sig;
    }

    cout << total << endl;
    return 0;
}