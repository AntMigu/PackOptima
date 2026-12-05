#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>

using namespace std;

struct Paquete {
    string codigo;
    string descripcion;
    int peso;
    int ganancia;
};

struct ResultadoCarga {
    int gananciaTotal;
    int pesoTotal;
    vector<Paquete> seleccionados;
};

// Algoritmo principal: Mochila 0/1 con Programacion Dinamica (bottom-up)
ResultadoCarga optimizarCargaDP(const vector<Paquete>& paquetes, int capacidad) {
    int n = paquetes.size();
    vector<vector<int>> dp(n + 1, vector<int>(capacidad + 1, 0));

    for (int i = 1; i <= n; i++) {
        int pesoActual = paquetes[i - 1].peso;
        int gananciaActual = paquetes[i - 1].ganancia;

        for (int w = 0; w <= capacidad; w++) {
            dp[i][w] = dp[i - 1][w];

            if (pesoActual <= w) {
                int conPaquete = gananciaActual + dp[i - 1][w - pesoActual];
                if (conPaquete > dp[i][w]) {
                    dp[i][w] = conPaquete;
                }
            }
        }
    }

    ResultadoCarga resultado;
    resultado.gananciaTotal = dp[n][capacidad];
    resultado.pesoTotal = 0;

    int w = capacidad;
    for (int i = n; i > 0 && w > 0; i--) {
        if (dp[i][w] != dp[i - 1][w]) {
            resultado.seleccionados.push_back(paquetes[i - 1]);
            resultado.pesoTotal += paquetes[i - 1].peso;
            w -= paquetes[i - 1].peso;
        }
    }

    reverse(resultado.seleccionados.begin(), resultado.seleccionados.end());
    return resultado;
}

void mostrarPaquetes(const vector<Paquete>& paquetes) {
    cout << left << setw(8) << "Codigo"
         << setw(25) << "Descripcion"
         << setw(12) << "Peso (kg)"
         << setw(12) << "Ganancia ($)" << endl;
    cout << string(57, '-') << endl;

    for (const auto& p : paquetes) {
        cout << left << setw(8) << p.codigo
             << setw(25) << p.descripcion
             << setw(12) << p.peso
             << "$" << p.ganancia << endl;
    }
}

void ejecutarYMostrar(const string& titulo, const vector<Paquete>& paquetes, int capacidad) {
    cout << "\n=========================================================" << endl;
    cout << " " << titulo << endl;
    cout << " Capacidad maxima de la camioneta: " << capacidad << " kg" << endl;
    cout << "=========================================================" << endl;

    cout << "\nPaquetes disponibles:" << endl;
    mostrarPaquetes(paquetes);

    ResultadoCarga res = optimizarCargaDP(paquetes, capacidad);

    cout << "\n>>> RESULTADO OPTIMO (Programacion Dinamica) <<<" << endl;
    if (res.seleccionados.empty()) {
        cout << "Ningun paquete cabe en la capacidad indicada." << endl;
    } else {
        mostrarPaquetes(res.seleccionados);
    }

    cout << "\nPeso total ocupado: " << res.pesoTotal << " kg / " << capacidad << " kg" << endl;
    cout << "Ganancia maxima obtenida: $" << res.gananciaTotal << endl;
    cout << "=========================================================\n" << endl;
}

void ejecutarPruebaPersonalizada() {
    int capacidad, cantidad;
    cout << "\nIngresa la capacidad maxima de la camioneta (kg): ";
    cin >> capacidad;

    cout << "Cuantos paquetes deseas registrar? ";
    cin >> cantidad;

    if (capacidad <= 0 || cantidad <= 0) {
        cout << "Error: la capacidad y la cantidad deben ser mayores a 0.\n";
        return;
    }

    vector<Paquete> paquetes;
    for (int i = 0; i < cantidad; i++) {
        Paquete p;
        cout << "\n--- Paquete " << (i + 1) << " ---" << endl;
        cout << "Codigo (ej. P01): ";
        cin >> p.codigo;
        cin.ignore();
        cout << "Descripcion: ";
        getline(cin, p.descripcion);
        cout << "Peso entero (kg): ";
        cin >> p.peso;
        cout << "Ganancia ($): ";
        cin >> p.ganancia;

        if (p.peso > 0 && p.ganancia >= 0) {
            paquetes.push_back(p);
        } else {
            cout << "Datos invalidos, paquete omitido." << endl;
        }
    }

    if (!paquetes.empty()) {
        ejecutarYMostrar("PRUEBA PERSONALIZADA", paquetes, capacidad);
    }
}

int main() {
    int opcion = 0;

    vector<Paquete> prueba1 = {
        {"P01", "Monitor LED", 6, 120},
        {"P02", "Caja de herramientas", 5, 100},
        {"P03", "Impresora compacta", 7, 150},
        {"P04", "Paquete de libros", 4, 70},
        {"P05", "Teclado mecanico", 3, 65}
    };

    vector<Paquete> prueba2 = {
        {"E01", "Servidor mini", 6, 180},
        {"E02", "Equipo de audio", 5, 140},
        {"E03", "Lote de refacciones", 5, 140},
        {"E04", "Bateria externa", 3, 70}
    };

    do {
        cout << "\n--- PACKOPTIMA | Avance 2 (Mochila 0/1 en C++) ---" << endl;
        cout << "1. Ejecutar Prueba 1 (Reparto estandar - 15 kg)" << endl;
        cout << "2. Ejecutar Prueba 2 (Caso optimo vs voraz - 10 kg)" << endl;
        cout << "3. Ingresar paquetes manualmente" << endl;
        cout << "4. Salir" << endl;
        cout << "Selecciona una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1:
                ejecutarYMostrar("PRUEBA 1: REPARTO ESTANDAR", prueba1, 15);
                break;
            case 2:
                ejecutarYMostrar("PRUEBA 2: CASO OPTIMO VS VORAZ", prueba2, 10);
                break;
            case 3:
                ejecutarPruebaPersonalizada();
                break;
            case 4:
                cout << "Saliendo de PackOptima..." << endl;
                break;
            default:
                cout << "Opcion no valida, intenta de nuevo." << endl;
        }
    } while (opcion != 4);

    return 0;
}
