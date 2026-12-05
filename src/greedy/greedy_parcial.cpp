// Avance parcial del enfoque Greedy.
// Pendiente: integrarlo al menu y completar la seleccion de paquetes.

#include <algorithm>
#include <vector>

struct PaqueteGreedy {
    int peso;
    int ganancia;
};

// Ordena de mayor a menor segun la ganancia obtenida por cada kg.
void ordenarPorRelacionGananciaPeso(std::vector<PaqueteGreedy>& paquetes) {
    std::sort(paquetes.begin(), paquetes.end(), [](const PaqueteGreedy& a,
                                                   const PaqueteGreedy& b) {
        double relacionA = static_cast<double>(a.ganancia) / a.peso;
        double relacionB = static_cast<double>(b.ganancia) / b.peso;
        return relacionA > relacionB;
    });
}

