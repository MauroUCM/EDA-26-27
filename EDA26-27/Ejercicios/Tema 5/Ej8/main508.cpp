// Mauro Martinez Montes
// EDA33
// Coste: O(n), n = numero de elementos de la lista

#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include "list_eda.h"

using namespace std;

//// función que resuelve el problema
//TipoSolucion resolver(TipoDatos datos) {
//
//
//}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
void resuelveCaso() {
    // leer los datos de la entrada
    list<int> datos;
    int elimNum, aux;

    // leer los datos de la entrada
    cin >> aux;
    while (aux != -1)
    {
        datos.push_back(aux);
        cin >> aux;
    }
    cin >> elimNum;

    // escribir original
    for (auto& num : datos) {
        cout << num << " ";
    }
    cout << "\n";

    datos.obliterate(elimNum);

    // escribir sol
    for (auto& num : datos) {
        cout << num << " ";
    }
    cout << "\n";
}

int main() {
    // Para la entrada por fichero.
    // Comentar para acepta el reto
#ifndef DOMJUDGE
    std::ifstream in("Ejercicios/Tema 5/Ej8/1.in");
    auto cinbuf = std::cin.rdbuf(in.rdbuf()); //save old buf and redirect std::cin to casos.txt
#endif 

    int numCasos;
    std::cin >> numCasos;
    for (int i = 0; i < numCasos; ++i)
        resuelveCaso();

    // Para restablecer entrada. Comentar para acepta el reto
#ifndef DOMJUDGE // para dejar todo como estaba al principio
    std::cin.rdbuf(cinbuf);
    system("PAUSE");
#endif

    return 0;
}