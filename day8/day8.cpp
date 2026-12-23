// Día 8: Divide y vencerás
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

string semilla;

// p empieza en 1
char letra(long long p) {                    
    long long L = semilla.size();

    //Caso base
    if (p <= L) {
        return semilla[p - 1];    
    }
    long long q = p - L;                      
    long long N = 1;                          
    while (N * (N + 1) / 2 < q) {
        N *= 2;       
    }

    long long lo = 1, hi = N;
    while (lo < hi) {
        long long m = (lo + hi) / 2;
        if (m * (m + 1) / 2 >= q) {
            hi = m; 
        } else {
            lo = m + 1;
        }
    }

    N = lo;
    long long j = q - (N - 1) * N / 2 - 1;    
    return letra(2 * N - 1 - j);              
}

int main(int argc, char* argv[]) {
    ifstream in(argc > 1 ? argv[1] : "input.txt");
    string w;
    long long inicio, longitud;
    in >> w >> semilla;                       
    in >> w >> w >> inicio;                   
    in >> w >> w >> longitud;                 

    string p1, p2;
    for (long long i = 0; i < longitud; i++) {
        p1 += letra(inicio + i);
        p2 += letra(inicio + 100000000000000LL + i);
    }
    cout << "Parte 1: " << p1 << endl;
    cout << "Parte 2: " << p2 << endl;
}
