# PackOptima

PackOptima es un proyecto en C++ para apoyar la carga de una camioneta de reparto local. El problema consiste en elegir los paquetes que generen la mayor ganancia posible sin superar la capacidad de peso disponible.

## Algoritmo implementado

El programa usa el problema de la Mochila 0/1 con Programación Dinámica, mediante un enfoque *bottom-up*. Se construye una tabla donde cada posición guarda la mejor ganancia posible usando una cantidad de paquetes y una capacidad determinada. Al final, se recorre la tabla para identificar cuáles paquetes forman la solución óptima.

Cada paquete solo se puede seleccionar una vez; por eso se trata de una mochila 0/1.

## Estructura del proyecto

```text
PackOptima/
├── src/
│   ├── main.cpp
│   └── greedy/
│       └── greedy_parcial.cpp
├── .gitignore
└── README.md
```

## Integrantes

- [Nombre 1]
- [Nombre 2]
- [Nombre 3]

## Estado actual: Avance 2

- Implementación funcional de la Mochila 0/1 con Programación Dinámica.
- Menú con dos casos de prueba y opción para ingresar paquetes manualmente.
- El algoritmo Greedy está iniciado en una rama aparte (`feature/greedy`): por ahora ordena los paquetes por relación ganancia/peso, pero todavía no está conectado al menú principal ni realiza la selección final.

## Compilación y ejecución

Desde la carpeta principal del proyecto:

```bash
g++ -std=c++17 -Wall -Wextra -o packoptima src/main.cpp
./packoptima
```

En Windows con PowerShell, ejecuta el programa así:

```powershell
.\packoptima.exe
```

