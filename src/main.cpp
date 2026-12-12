#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <string>
#include <vector>

using namespace std;

struct Paquete {
    string codigo;
    string descripcion;
    int peso;
    int ganancia;
};

struct ResultadoCarga {
    int gananciaTotal = 0;
    int pesoTotal = 0;
    vector<Paquete> seleccionados;
};

struct Medicion {
    ResultadoCarga resultado;
    double milisegundosPromedio = 0.0;
};

// Programacion Dinamica bottom-up para la mochila 0/1.
// dp[i][w] almacena la mejor ganancia con los primeros i paquetes y capacidad w.
ResultadoCarga optimizarCargaDP(const vector<Paquete>& paquetes, int capacidad) {
    const int n = static_cast<int>(paquetes.size());
    vector<vector<int>> dp(n + 1, vector<int>(capacidad + 1, 0));

    for (int i = 1; i <= n; ++i) {
        const int peso = paquetes[i - 1].peso;
        const int ganancia = paquetes[i - 1].ganancia;

        for (int w = 0; w <= capacidad; ++w) {
            dp[i][w] = dp[i - 1][w];
            if (peso <= w) {
                dp[i][w] = max(dp[i][w], ganancia + dp[i - 1][w - peso]);
            }
        }
    }

    ResultadoCarga resultado;
    resultado.gananciaTotal = dp[n][capacidad];

    // Reconstruye los paquetes que componen la solucion optima.
    int w = capacidad;
    for (int i = n; i > 0 && w > 0; --i) {
        if (dp[i][w] != dp[i - 1][w]) {
            resultado.seleccionados.push_back(paquetes[i - 1]);
            resultado.pesoTotal += paquetes[i - 1].peso;
            w -= paquetes[i - 1].peso;
        }
    }

    reverse(resultado.seleccionados.begin(), resultado.seleccionados.end());
    return resultado;
}

// Algoritmo voraz: prioriza la mayor relacion ganancia/peso.
// Es rapido, pero para mochila 0/1 no garantiza una solucion optima.
ResultadoCarga optimizarCargaVoraz(const vector<Paquete>& paquetes, int capacidad) {
    vector<int> indices(paquetes.size());
    iota(indices.begin(), indices.end(), 0);

    sort(indices.begin(), indices.end(), [&paquetes](int a, int b) {
        const double relacionA = static_cast<double>(paquetes[a].ganancia) / paquetes[a].peso;
        const double relacionB = static_cast<double>(paquetes[b].ganancia) / paquetes[b].peso;
        if (relacionA == relacionB) {
            return paquetes[a].ganancia > paquetes[b].ganancia;
        }
        return relacionA > relacionB;
    });

    ResultadoCarga resultado;
    for (int indice : indices) {
        const Paquete& paquete = paquetes[indice];
        if (resultado.pesoTotal + paquete.peso <= capacidad) {
            resultado.seleccionados.push_back(paquete);
            resultado.pesoTotal += paquete.peso;
            resultado.gananciaTotal += paquete.ganancia;
        }
    }
    return resultado;
}

void mostrarPaquetes(const vector<Paquete>& paquetes) {
    cout << left << setw(10) << "Codigo" << setw(27) << "Descripcion"
         << setw(12) << "Peso (kg)" << "Ganancia ($)" << '\n';
    cout << string(65, '-') << '\n';
    for (const Paquete& p : paquetes) {
        cout << left << setw(10) << p.codigo << setw(27) << p.descripcion
             << setw(12) << p.peso << '$' << p.ganancia << '\n';
    }
}

void mostrarResultado(const string& nombre, const ResultadoCarga& resultado, int capacidad) {
    cout << "\n>>> " << nombre << " <<<\n";
    if (resultado.seleccionados.empty()) {
        cout << "Ningun paquete cabe en la capacidad indicada.\n";
    } else {
        mostrarPaquetes(resultado.seleccionados);
    }
    cout << "Peso total: " << resultado.pesoTotal << " kg / " << capacidad << " kg\n";
    cout << "Ganancia total: $" << resultado.gananciaTotal << "\n";
}

void ejecutarComparacion(const string& titulo, const vector<Paquete>& paquetes, int capacidad) {
    cout << "\n=========================================================\n";
    cout << titulo << " | Capacidad: " << capacidad << " kg\n";
    cout << "=========================================================\n";
    cout << "Paquetes disponibles:\n";
    mostrarPaquetes(paquetes);

    const ResultadoCarga dp = optimizarCargaDP(paquetes, capacidad);
    const ResultadoCarga voraz = optimizarCargaVoraz(paquetes, capacidad);
    mostrarResultado("PROGRAMACION DINAMICA (optima)", dp, capacidad);
    mostrarResultado("VORAZ POR GANANCIA/PESO", voraz, capacidad);
    cout << "Diferencia de ganancia (DP - Voraz): $"
         << dp.gananciaTotal - voraz.gananciaTotal << "\n";
}

vector<Paquete> generarPaquetes(int cantidad, unsigned int semilla) {
    mt19937 generador(semilla);
    uniform_int_distribution<int> pesos(1, 30);
    uniform_int_distribution<int> ganancias(10, 200);
    vector<Paquete> paquetes;
    paquetes.reserve(cantidad);

    for (int i = 0; i < cantidad; ++i) {
        paquetes.push_back({"B" + to_string(i + 1), "Paquete generado " + to_string(i + 1),
                            pesos(generador), ganancias(generador)});
    }
    return paquetes;
}

template <typename Algoritmo>
Medicion medirAlgoritmo(Algoritmo algoritmo, const vector<Paquete>& paquetes,
                        int capacidad, int repeticiones) {
    ResultadoCarga ultimoResultado;
    const auto inicio = chrono::high_resolution_clock::now();
    for (int i = 0; i < repeticiones; ++i) {
        ultimoResultado = algoritmo(paquetes, capacidad);
    }
    const auto fin = chrono::high_resolution_clock::now();
    const double totalMs = chrono::duration<double, milli>(fin - inicio).count();
    return {ultimoResultado, totalMs / repeticiones};
}

// Ejecuta tres tamanos reproducibles y muestra tiempos reales medidos con chrono.
void ejecutarPruebasExperimentales() {
    struct CasoPrueba { string nombre; int cantidad; int capacidad; };
    const vector<CasoPrueba> casos = {
        {"Pequeno", 30, 150},
        {"Mediano", 120, 600},
        {"Grande", 300, 1500}
    };
    const int repeticiones = 10;

    cout << "\n=== PRUEBAS EXPERIMENTALES AUTOMATIZADAS ===\n";
    cout << "Cada algoritmo se ejecuta " << repeticiones
         << " veces por caso; se muestra el promedio en ms.\n\n";
    cout << left << setw(10) << "Tamano" << setw(12) << "Paquetes" << setw(13)
         << "Capacidad" << setw(18) << "DP (ms)" << setw(18) << "Voraz (ms)"
         << setw(16) << "Ganancia DP" << "Ganancia Voraz\n";
    cout << string(100, '-') << '\n';

    for (size_t i = 0; i < casos.size(); ++i) {
        const CasoPrueba& caso = casos[i];
        const vector<Paquete> paquetes = generarPaquetes(caso.cantidad, 2026U + static_cast<unsigned int>(i));
        const Medicion dp = medirAlgoritmo(optimizarCargaDP, paquetes, caso.capacidad, repeticiones);
        const Medicion voraz = medirAlgoritmo(optimizarCargaVoraz, paquetes, caso.capacidad, repeticiones);

        cout << left << setw(10) << caso.nombre << setw(12) << caso.cantidad
             << setw(13) << caso.capacidad << setw(18) << fixed << setprecision(4)
             << dp.milisegundosPromedio << setw(18) << voraz.milisegundosPromedio
             << setw(16) << dp.resultado.gananciaTotal << voraz.resultado.gananciaTotal << '\n';
    }
    cout << "\nInterpretacion: DP siempre obtiene una ganancia mayor o igual que Voraz,\n"
         << "pero usa mas tiempo y memoria porque evalua todas las capacidades posibles.\n";
}

void ejecutarPruebaPersonalizada() {
    int capacidad = 0;
    int cantidad = 0;
    cout << "\nCapacidad maxima de la camioneta (kg): ";
    cin >> capacidad;
    cout << "Cantidad de paquetes: ";
    cin >> cantidad;

    if (capacidad <= 0 || cantidad <= 0) {
        cout << "Error: la capacidad y la cantidad deben ser mayores a cero.\n";
        return;
    }

    vector<Paquete> paquetes;
    for (int i = 0; i < cantidad; ++i) {
        Paquete paquete;
        cout << "\nPaquete " << i + 1 << "\nCodigo: ";
        cin >> paquete.codigo;
        cin.ignore();
        cout << "Descripcion: ";
        getline(cin, paquete.descripcion);
        cout << "Peso entero (kg): ";
        cin >> paquete.peso;
        cout << "Ganancia ($): ";
        cin >> paquete.ganancia;
        if (paquete.peso > 0 && paquete.ganancia >= 0) {
            paquetes.push_back(paquete);
        } else {
            cout << "Datos invalidos: paquete omitido.\n";
        }
    }
    if (!paquetes.empty()) {
        ejecutarComparacion("PRUEBA PERSONALIZADA", paquetes, capacidad);
    }
}

int main() {
    const vector<Paquete> prueba1 = {
        {"P01", "Monitor LED", 6, 120}, {"P02", "Caja de herramientas", 5, 100},
        {"P03", "Impresora compacta", 7, 150}, {"P04", "Paquete de libros", 4, 70},
        {"P05", "Teclado mecanico", 3, 65}
    };
    const vector<Paquete> prueba2 = {
        {"E01", "Servidor mini", 6, 180}, {"E02", "Equipo de audio", 5, 140},
        {"E03", "Lote de refacciones", 5, 140}, {"E04", "Bateria externa", 3, 70}
    };

    int opcion = 0;
    do {
        cout << "\n--- PACKOPTIMA | EXAMEN FINAL ---\n"
             << "1. Comparar algoritmos: prueba 1\n"
             << "2. Comparar algoritmos: prueba 2\n"
             << "3. Ingresar paquetes manualmente\n"
             << "4. Ejecutar pruebas experimentales automaticas\n"
             << "5. Salir\nSelecciona una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1: ejecutarComparacion("PRUEBA 1: REPARTO ESTANDAR", prueba1, 15); break;
            case 2: ejecutarComparacion("PRUEBA 2: CASO DP VS VORAZ", prueba2, 10); break;
            case 3: ejecutarPruebaPersonalizada(); break;
            case 4: ejecutarPruebasExperimentales(); break;
            case 5: cout << "Saliendo de PackOptima...\n"; break;
            default: cout << "Opcion no valida.\n";
        }
    } while (opcion != 5);
    return 0;
}
