// Dia 1 - Tablas hash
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

    vector<long long> ids;
    long long num;
    while (in >> num) {
        ids.push_back(num);
    }

    int tam = (int)ids.size() * 2 + 1;
    if (tam < 11) tam = 11;
    HashTable<int> tabla(tam);
    vector<long long> unicos;

    // Contamos apariciones de cada ID usando la tabla hash
    for (int i = 0; i < (int)ids.size(); i++) {
        string clave = to_string(ids[i]);
        if (!tabla.contains(clave)) {
            tabla.insert(clave, 1);
            unicos.push_back(ids[i]);
        } else {
            int cant = tabla.search(clave);
            tabla.remove(clave);
            tabla.insert(clave, cant + 1);
        }
    }

    if ((int)unicos.size() < 3) {
        cout << "No hay suficientes IDs distintos" << endl;
        return 1;
    }

    long long id1 = 0, id2 = 0, id3 = 0;
    int f1 = 0, f2 = 0, f3 = 0;

    for (int i = 0; i < (int)unicos.size(); i++) {
        long long actual = unicos[i];
        int veces = tabla.search(to_string(actual));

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
