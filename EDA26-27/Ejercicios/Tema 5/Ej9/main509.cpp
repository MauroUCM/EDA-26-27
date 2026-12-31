// Mauro Martinez Montes
// EDA33
// Coste: O(n), n = numero de elementos en el list

#include <iostream>
#include <iomanip>
#include <fstream>
#include <list>

using namespace std;

//// función que resuelve el problema
void stalinSort(list<int>& datos) {
    if (datos.size() != 0) {
        for (auto it = ++datos.begin(); it != datos.end();) {
            if (*it < *prev(it)) {
                it = datos.erase(it);
            }
            else it++;
        }
    }
}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
void resuelveCaso() {
    // leer los datos de la entrada
    list<int> datos;
    int aux;
    
    cin >> aux;
    while (aux != -1)
    {
        datos.push_back(aux);
        cin >> aux;
    }

    stalinSort(datos);

    // escribir sol
    for (int sol : datos) {
        cout << sol << " ";
    }
    cout << "\n";
}

int main() {
    // Para la entrada por fichero.
    // Comentar para acepta el reto
#ifndef DOMJUDGE
    std::ifstream in("Ejercicios/Tema 5/Ej9/1.in");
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