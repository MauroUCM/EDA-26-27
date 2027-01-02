// Mauro Martinez Montes
// EDA33
// Coste: O(n), n = numero de nodos

#include <iostream>
#include <iomanip>
#include <fstream>
#include "bintree_eda.h"
using namespace std;

template <class T>
int nodos(bintree<T> const& tree) {
    if (!tree.empty()) {
        return nodos(tree.left()) + nodos(tree.right()) + 1;
    }
    else return 0;
}

template <class T>
int hojas(bintree<T> const& tree) {
    if (!tree.empty()) {
        int n;
        n = hojas(tree.right()) + hojas(tree.left());

        if (n == 0) return 1;
        else return n;
    }
    else return 0;
}

template <class T>
int altura(bintree<T> const& tree) {
    if (!tree.empty()) {
        int r = altura(tree.right()), l = altura(tree.left());

        if (r > l) return r + 1;
        else return l + 1;
    }
    else return 0;
}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
void resuelveCaso() {
    // leer los datos de la entrada
    int n;
    bintree<char> tree;
    tree = leerArbol('.');
    cout << nodos(tree) << " " << hojas(tree) << " " << altura(tree) << endl;
}


int main() {
    // Para la entrada por fichero.
    // Comentar para acepta el reto
#ifndef DOMJUDGE
    std::ifstream in("Ejercicios/Tema 6/Ej1/1.in");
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
