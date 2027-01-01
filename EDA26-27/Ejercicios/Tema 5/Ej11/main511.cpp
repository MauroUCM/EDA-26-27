// Mauro Martinez Montes
// EDA33
// Coste: O(n)
// Cuestión: Si, ya que desde fuera podría enlazar los nodos manualmente entre ellos 
//           sin tener que borrar los "viejos" e insertar los "nuevos"

#include <iostream>
#include <iomanip>
#include <fstream>
#include "list_eda.h"
using namespace std;


void adelantar(list<char>& l, int pos, int lon, int k) {
    int n = l.size();

    // casos no validos
    if (pos >= n || k > pos || lon == 0 || k == 0) return;

    list<char>::iterator indc = l.begin();
    list<char>::iterator auxIt = l.begin();
    list<char> auxList;

    // se ubica el iterador indice sobre el nodo a mover
    for (int i = 0; i < pos; i++) ++indc;
        
    // se consume el nodo
    for (int o = 0; o < lon; o++) {
        auxList.push_back(*indc);
        indc = l.erase(indc);
        if (indc == l.end()) indc = l.last();  // reinicio en caso de que se salga fuera
    }

    // se coloca el iteradpr indice sobre la nueva posicion
    for (int p = 0; p < k ; p++) {
        --indc;

        if (indc == l.end()) indc = l.last();  // reinicio en caso de que se salga fuera
    }

    // se inserta los nodos a mover
    for (char& ins : auxList) {
        indc = l.insert(indc, ins);
        ++indc;
    }
}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
void resuelveCaso() {
    char e;
    int n, pos, lon, k;
    list<char> l;

    // leer los datos de la entrada
    cin >> n >> pos >> lon >> k;
    for (int i = 0; i < n; ++i) {
        cin >> e;
        l.push_back(e);
    }

    adelantar(l, pos, lon, k);

    // Mostrar lista
    for (char e : l) cout << e << " ";
    cout << endl;
}


//#define DOMJUDGE
int main() {
    // Para la entrada por fichero.
    // Comentar para acepta el reto
#ifndef DOMJUDGE
    std::ifstream in("Ejercicios/Tema 5/Ej11/1.in");
    auto cinbuf = std::cin.rdbuf(in.rdbuf()); //save old buf and redirect std::cin to casos.txt
#endif

    int numCasos;
    std::cin >> numCasos;
    for (int i = 0; i < numCasos; ++i)
        resuelveCaso();

    // Para restablecer entrada. Comentar para acepta el reto
#ifndef DOMJUDGE // para dejar todo como estaba al principio
    std::cin.rdbuf(cinbuf);
    //system("PAUSE");
#endif

    return 0;
}
