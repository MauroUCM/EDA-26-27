// Mauro Martinez Montes
// EDA33
// Coste: O(n), siendo n el tamaño del queue que recibe la insercion

#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include "queue_eda.h"

using namespace std;

// función que resuelve el problema
void resolver() {


}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
void resuelveCaso() { 
    // leer los datos de la entrada
    queue<int> mQueue, OGqueue, colegas;
    int pring, aux;
    
    cin >> aux;
    while (aux != -1)
    {
        mQueue.push(aux);
        cin >> aux;
    }
    OGqueue = mQueue;

    cin >> pring >> aux;
    while (aux != -1)
    {
        colegas.push(aux);
        cin >> aux;
    }

    mQueue.colar(pring, colegas);

    // escribir sol
    while (!OGqueue.empty())
    {
        cout << OGqueue.front() << " ";
        OGqueue.pop();
    }
    cout << "\n";
    while (!mQueue.empty())
    {
        cout << mQueue.front() << " ";
        mQueue.pop();
    }
    cout << "\n";
}

int main() {
    // Para la entrada por fichero.
    // Comentar para acepta el reto
#ifndef DOMJUDGE
    std::ifstream in("Ejercicios/Tema 5/Ej6/1.in");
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