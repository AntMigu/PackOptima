# Guion para video demostrativo (6-7 minutos)

## 0:00-0:40 - Presentacion

“Somos el equipo [nombres] y presentamos PackOptima. El proyecto optimiza la carga de una camioneta de reparto: buscamos la mayor ganancia sin sobrepasar el peso maximo.”

## 0:40-1:30 - Problema y datos

“Cada paquete tiene codigo, descripcion, peso y ganancia. Es una Mochila 0/1 porque un paquete se toma completo o no se toma. La entrada es la lista de paquetes y la capacidad; la salida son los paquetes elegidos, peso y ganancia.”

## 1:30-2:45 - Algoritmos y estrategia

“Usamos Programacion Dinamica bottom-up. Su tabla guarda la mejor ganancia para cada cantidad de paquetes y capacidad; por eso encuentra el optimo. Tambien usamos un algoritmo Voraz: ordena por ganancia/peso y carga cada paquete que cabe. Es mas rapido, pero no siempre es optimo.”

## 2:45-3:50 - Demostracion funcional

Ejecutar opcion 2. Explicar que DP obtiene 280 al elegir E02 y E03. Mostrar que Voraz toma E01 y E04, obtiene 250, y por tanto se observa la diferencia entre una decision local y una optima global.

## 3:50-5:10 - Pruebas experimentales

Ejecutar opcion 4. “El programa genera automaticamente casos pequeno, mediano y grande; cada algoritmo se ejecuta diez veces y se muestra el promedio en milisegundos con `std::chrono`.” Mostrar la tabla y leer los valores reales obtenidos en su computadora.

## 5:10-6:10 - Complejidad y analisis

“DP tiene complejidad O(nC) en tiempo y memoria; por eso aumenta al crecer paquetes y capacidad. Voraz tiene O(n log n), principalmente por ordenar. Los tiempos confirman que Voraz es mas rapido, pero DP da una ganancia mayor o igual.”

## 6:10-6:40 - Conclusiones

“La eleccion depende de la necesidad: DP se usa si se busca la ganancia optima y hay recursos suficientes; Voraz si se necesita rapidez y se acepta que la solucion pueda no ser la mejor. El codigo, README e informe estan disponibles en el repositorio.”

# Respuestas sugeridas para la rubrica

| Criterio | Respuesta para marcar/explicar |
|---|---|
| Planteamiento y diseno (5) | El problema, entradas, salida, alcance y limitaciones estan definidos. DP y Voraz son pertinentes y la eleccion se justifica mediante el balance entre optimalidad y eficiencia. |
| Implementacion y funcionamiento (5) | `main.cpp` implementa ambos algoritmos sin bibliotecas que resuelvan la mochila. El menu permite casos definidos, datos manuales y pruebas automaticas. |
| Analisis y experimentacion (5) | La opcion 4 ejecuta tres tamanos (30, 120 y 300 paquetes), mide promedios reales en ms, compara ganancias y permite completar la tabla del informe con la salida obtenida. |
| Documentacion y demostracion (5) | README incluye compilacion y uso; el informe explica problema, objetivos, algoritmos, estructuras, implementacion, experimentos, complejidad y conclusiones; el video sigue el guion de 6-7 minutos. |

## Antes de enviar

- Reemplazar los nombres de integrantes en README e informe.
- Ejecutar opcion 4 y llenar la tabla del informe con los valores reales mostrados.
- Grabar el video siguiendo el guion.
- Entregar el enlace publico del repositorio, el PDF final, el video y la rubrica solicitada.
