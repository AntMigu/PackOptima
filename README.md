# PackOptima

PackOptima es un proyecto en C++ para apoyar la carga de una camioneta de reparto local. El problema consiste en elegir los paquetes que generen la mayor ganancia posible sin superar la capacidad de peso disponible.

## Algoritmos implementados

1. **Programación Dinámica (Mochila 0/1, bottom-up):** construye una tabla donde cada posición guarda la mejor ganancia posible usando una cantidad de paquetes y una capacidad determinada. Después reconstruye los paquetes de la solución óptima.

2. **Algoritmo Voraz (Greedy):** ordena los paquetes por su relación ganancia/peso y agrega cada paquete que aún cabe. Es rápido, aunque no siempre alcanza la ganancia óptima de una mochila 0/1.

Cada paquete solo se puede seleccionar una vez; por eso se trata de una mochila 0/1.

## Estructura del proyecto

```text
PackOptima/
├── src/
│   ├── main.cpp
├── .gitignore
└── README.md
```

## Integrantes

- [Nombre 1]
- [Nombre 2]
- [Nombre 3]

## Estado actual: Examen Final

- Dos algoritmos funcionales para el mismo problema: Programación Dinámica y Voraz.
- Menú con dos casos de prueba, ingreso manual y módulo de experimentación.
- Pruebas experimentales automatizadas para tamaños pequeño, mediano y grande, con tiempos reales medidos en milisegundos mediante `std::chrono`.

## Compilación y ejecución

Desde la carpeta principal del proyecto:

```bash
c++ -std=c++17 -Wall -Wextra -o packoptima src/main.cpp
./packoptima
```

En Windows con PowerShell, ejecuta el programa así:

```powershell
.\packoptima.exe
```

En el menú, selecciona la opción **4** para ejecutar las pruebas experimentales.

