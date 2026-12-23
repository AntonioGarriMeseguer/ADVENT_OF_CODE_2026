// Día 7: Árboles
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <map>
#include <iomanip>
using namespace std;

struct Nodo {
    string tipo;            
    string hijo1, hijo2;
    double x = 0, y = 0;    
};
map<string, Nodo> nodos;    

struct Punto { double x, y; };

// Recorrido en postorden
Punto evaluar(const string& nombre) {
    const Nodo& n = nodos.at(nombre);
    if (n.tipo == "at"){
        return {n.x, n.y};
    }
    if (n.tipo == "from") {
        Punto h = evaluar(n.hijo1);
        return {h.x + n.x, h.y + n.y};
    }
    Punto a = evaluar(n.hijo1), b = evaluar(n.hijo2);
    return {(a.x + b.x) / 2, (a.y + b.y) / 2};
}

Nodo leerNodo(stringstream& ss) {
    Nodo n;
    string w, coords, aux;
    ss >> w;
    if (w == "at"){ 
        n.tipo = "at"; 
        ss >> coords; 
    }
    else if (w == "between"){ 
        n.tipo = "between"; 
        ss >> n.hijo1 >> aux >> n.hijo2; 
    }
    else{ 
        n.tipo = "from"; 
        coords = w; ss >> aux >> n.hijo1; 
    }
    if (!coords.empty()) {
        n.x = stod(coords.substr(0, coords.find(',')));
        n.y = stod(coords.substr(coords.find(',') + 1));
    }
    return n;
}

int main(int argc, char* argv[]) {
    ifstream in(argc > 1 ? argv[1] : "input.txt");
    string linea, nombre, is;
    while (getline(in, linea)) {
        stringstream ss(linea);
        if (ss >> nombre >> is){
            nodos[nombre] = leerNodo(ss);
        }
    }

    cout << setprecision(15);
    string buscados[2] = {"SHOVEL", "X"};
    if (argc > 2) buscados[0] = buscados[1] = argv[2];
    for (int i = 0; i < 2; i++) {
        cout << "Parte " << i + 1 << " (" << buscados[i] << "): ";
        if (!nodos.count(buscados[i])){ 
            cout << "no existe en el input" << endl; 
            continue; 
            }
        Punto p = evaluar(buscados[i]);
        cout << p.x << "," << p.y << endl;
    }
}
