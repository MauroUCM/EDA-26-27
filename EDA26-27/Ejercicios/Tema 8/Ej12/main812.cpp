// Mauro Martinez Montes
// EDA33

#include <iostream>
#include <stdexcept>
#include <fstream>
#include <sstream>
#include <vector>
#include <list>
#include <map>
#include <unordered_map>
#include <set>

using namespace std;

using Medicamento = string;
using Keyword = string;
using Caducidad = string;

class GestorMedicamentos {
private:
    // Palabra clave -> medicamentos
    unordered_map<Keyword, set<Medicamento>> byKeyword;
    // Medicamento -> cajas
    unordered_map<Medicamento, map<Caducidad, int>> stock;
    // Fecha -> medicamento
    map<Caducidad, set<Medicamento>> byFecha;

public:
    // Complejidad: O(1)
    GestorMedicamentos() {};

    // Complejidad: O(log(n)), n = numero de elementos a insertar
    void comprar(Medicamento const& nombre, Caducidad const& fecha, int unids, list<Keyword> const& keywords) {
        for (Keyword const& k : keywords)
            byKeyword[k].insert(nombre);

        if (unids > 0) {
            auto res = stock[nombre].emplace(fecha, 0);
            res.first->second += unids;
            if (res.second)
                byFecha[fecha].insert(nombre);
        }
    }

    // Complejidad: O(n), n = numero de cajas en stock
    list<pair<int, Caducidad>> existencias(Medicamento const& nombre) {
        list<pair<int, Caducidad>> exis;
        auto med = stock.find(nombre);
        if (med != stock.end())
            for (auto const& [f, unids] : med->second)
                exis.push_back({ unids, f });
        return exis;
    }

    // Complejidad: O(log(n)), n = numero de cajas en stock
    void consumir(Medicamento const& nombre) {
        auto med = stock.find(nombre);
        if (med != stock.end()) {
            auto caja = med->second.begin();
            if (--caja->second == 0) {
                auto indice = byFecha.find(caja->first);
                indice->second.erase(nombre);
                if (indice->second.empty())
                    byFecha.erase(indice);
                med->second.erase(caja);
                if (med->second.empty())
                    stock.erase(med);
            }
        }
    }

    // Complejidad: O(1)
    list<Medicamento> buscar(Keyword const& keyword) {
        auto it = byKeyword.find(keyword);
        if (it != byKeyword.end()) {
            return list<Medicamento>(it->second.begin(), it->second.end());
        }
        else return {};
    }

    // Complejidad: O(n), n = cajas caducadas
    void quitarCaducados(Caducidad const& fecha) {
        auto indice = byFecha.begin();
        while (indice != byFecha.end() && indice->first < fecha) {
            for (Medicamento const& nombre : indice->second) {
                auto med = stock.find(nombre);
                med->second.erase(med->second.begin());
                if (med->second.empty()) 
                    stock.erase(med);
            }
            indice = byFecha.erase(indice);
        }
    }
};


bool resuelveCaso() {
    string comando;
    Medicamento nombre; Caducidad fecha; Keyword keyword;
    cin >> comando;
    if (!cin) return false;

    GestorMedicamentos gestor;
    while (comando != "FIN") {
        try {
            if (comando == "comprar") {
                int unids; string linea;
                cin >> nombre >> fecha >> unids;
                cin.get(); // Para consumir el espacio
                list<Keyword> keywords;
                getline(cin, linea);
                stringstream ss(linea);
                while (ss >> keyword) {
                    if (keyword.back() == '\r') keyword.pop_back();
                    keywords.push_back(keyword);
                }
                gestor.comprar(nombre, fecha, unids, keywords);
            }
            else if (comando == "existencias") {
                cin >> nombre;
                auto existencias = gestor.existencias(nombre);
                if (existencias.empty()) cout << "No hay existencias de " << nombre << endl;
                else {
                    cout << "Existencias de " << nombre << ":\n";
                    for (auto const& [unids, f] : existencias)
                        cout << "\t" << unids << " unidades caducan el " << f << endl;
                }
            }
            else if (comando == "consumir") {
                cin >> nombre;
                gestor.consumir(nombre);
            }
            else if (comando == "buscar") {
                cin >> keyword;
                cout << "Medicamentos relacionados con " << keyword << ":";
                for (Medicamento const& m : gestor.buscar(keyword))
                    cout << " " << m;
                cout << endl;
            }
            else if (comando == "quitarCaducados") {
                cin >> fecha;
                gestor.quitarCaducados(fecha);
            }
        }
        catch (std::exception& e) { // Está por genericidad, pero el TAD no debería lanzar ninguna excepción
            cout << "ERROR: " << e.what() << "\n";
        }
        cin >> comando;
    }

    cout << "---\n";
    return true;
}


//#define DOMJUDGE
int main() {
#ifndef DOMJUDGE
    ifstream in("Ejercicios/Tema 8/Ej12/1.in");
    auto cinbuf = std::cin.rdbuf(in.rdbuf()); //save old buf and redirect std::cin to casos.txt
#endif

    while (resuelveCaso()) {}

#ifndef DOMJUDGE // para dejar todo como estaba al principio
    std::cin.rdbuf(cinbuf);
#endif
    return 0;
}
