# PackOptima: optimizacion de carga para reparto local

**Curso:** Analisis y Diseno de Algoritmos  
**Integrantes:** [Nombre 1], [Nombre 2], [Nombre 3]  
**Repositorio:** https://github.com/AntMigu/PackOptima

## 1. Introduccion y planteamiento del problema

Una camioneta de reparto local tiene una capacidad limitada de peso y debe transportar paquetes con diferentes pesos y ganancias asociadas. El problema consiste en decidir que paquetes cargar para maximizar la ganancia total sin superar la capacidad disponible. Cada paquete puede cargarse una sola vez, por lo que se modela como una Mochila 0/1.

La entrada es una lista de paquetes, donde cada paquete tiene codigo, descripcion, peso entero en kilogramos y ganancia entera. Tambien se recibe la capacidad maxima de la camioneta. La salida indica los paquetes seleccionados, el peso ocupado y la ganancia obtenida por cada algoritmo.

El alcance es comparar dos alternativas para el mismo problema: una solucion exacta por Programacion Dinamica y una solucion heuristica por enfoque Voraz. No se consideran fracciones de paquetes, multiples camionetas, rutas ni costos de combustible.

## 2. Objetivos

### Objetivo general

Desarrollar y comparar algoritmos en C++ para optimizar la carga de una camioneta de reparto bajo una restriccion de capacidad.

### Objetivos especificos

- Implementar la Mochila 0/1 mediante Programacion Dinamica bottom-up.
- Implementar un algoritmo Voraz que priorice la relacion ganancia/peso.
- Medir los tiempos de ejecucion para instancias pequena, mediana y grande.
- Comparar la calidad de las soluciones y su complejidad teorica.

## 3. Diseno de algoritmos y estrategia aplicada

### 3.1 Programacion Dinamica

La funcion `optimizarCargaDP` usa una matriz `dp`. La celda `dp[i][w]` representa la mayor ganancia posible usando los primeros `i` paquetes con capacidad `w`. Para cada paquete se compara no tomarlo con tomarlo si su peso cabe. Al terminar, se recorre la tabla hacia atras para reconstruir los paquetes elegidos. Esta estrategia garantiza la solucion optima porque evalua sistematicamente las decisiones incluir/no incluir de cada paquete para todas las capacidades.

### 3.2 Algoritmo Voraz

La funcion `optimizarCargaVoraz` crea un vector de indices y lo ordena de mayor a menor por la relacion `ganancia / peso`. Luego recorre ese orden e incorpora un paquete solo si todavia cabe. Esta estrategia es util para obtener una respuesta rapida, pero no garantiza optimalidad en Mochila 0/1: una eleccion local atractiva puede impedir una combinacion global de mayor ganancia.

### 3.3 Justificacion

Se eligio Programacion Dinamica porque el proyecto requiere una solucion exacta para una capacidad discreta. Se eligio Voraz para contrastar una alternativa de menor costo computacional. La comparacion permite observar el intercambio entre calidad de la solucion y rendimiento.

## 4. Estructuras de datos e implementacion

`Paquete` agrupa codigo, descripcion, peso y ganancia. `vector<Paquete>` almacena la coleccion de entrada y los paquetes seleccionados. `ResultadoCarga` contiene la ganancia total, el peso total y la solucion. La tabla `vector<vector<int>> dp` almacena los subproblemas de Programacion Dinamica. Para el enfoque Voraz se usa `vector<int> indices`, evitando modificar el orden original de los paquetes.

El menu permite ejecutar dos casos definidos, ingresar datos manualmente y lanzar pruebas automaticas. La opcion 4 genera entradas reproducibles con `mt19937` y semillas fijas. Para cada tamano ejecuta los dos algoritmos diez veces y calcula el tiempo promedio con `std::chrono::high_resolution_clock`, en milisegundos.

## 5. Pruebas y analisis experimental

Las pruebas automaticas usan los siguientes casos:

| Tamano | Paquetes | Capacidad | Repeticiones |
|---|---:|---:|---:|
| Pequeno | 30 | 150 kg | 10 |
| Mediano | 120 | 600 kg | 10 |
| Grande | 300 | 1500 kg | 10 |

Para registrar los datos reales, se compila el programa, se selecciona la opcion 4 y se copia la salida en la siguiente tabla. Esta ejecucion es necesaria porque los milisegundos dependen del procesador, compilador y carga del equipo.

| Tamano | DP (ms) | Voraz (ms) | Ganancia DP | Ganancia Voraz | Diferencia |
|---|---:|---:|---:|---:|---:|
| Pequeno | ____ | ____ | ____ | ____ | ____ |
| Mediano | ____ | ____ | ____ | ____ | ____ |
| Grande | ____ | ____ | ____ | ____ | ____ |

El resultado esperado es que la ganancia de Programacion Dinamica sea mayor o igual que la del enfoque Voraz. Al aumentar el numero de paquetes y la capacidad, el tiempo de DP debe aumentar con mayor rapidez; el Voraz suele conservar tiempos bajos porque predomina el ordenamiento. En la prueba manual denominada “Caso DP vs Voraz”, con capacidad 10, DP puede elegir los paquetes E02 y E03 para obtener 280, mientras que el criterio voraz toma E01 y E04 para obtener 250. El caso evidencia que Voraz no siempre es optimo.

## 6. Analisis de complejidad

Para `n` paquetes y capacidad entera `C`, Programacion Dinamica tiene tiempo O(nC) y memoria O(nC), pues llena una tabla de `(n + 1) x (C + 1)` y realiza una comparacion constante por celda. Su mejor y peor caso tienen el mismo orden asintotico porque recorre toda la tabla.

El algoritmo Voraz ordena `n` indices y luego recorre una vez el vector; su tiempo es O(n log n) y su memoria adicional es O(n). En el mejor y peor caso el ordenamiento domina. Experimentalmente, la diferencia se debe apreciar sobre todo en el caso grande. Sin embargo, un menor tiempo no implica mejor solucion: DP se prefiere cuando se necesita garantizar la mayor ganancia y la capacidad permite construir la tabla; Voraz se prefiere cuando se requiere una respuesta rapida o las instancias son muy grandes.

## 7. Conclusiones

1. PackOptima resuelve un problema realista de seleccion de paquetes usando dos estrategias de diseno estudiadas en el curso.
2. Programacion Dinamica entrega una solucion optima para la Mochila 0/1, a cambio de mayor uso de tiempo y memoria conforme aumenta la capacidad.
3. El enfoque Voraz es mas ligero y rapido, pero su criterio local de ganancia/peso puede perder combinaciones de mayor valor global.
4. Las pruebas automatizadas permiten obtener resultados reproducibles y comparar los algoritmos bajo los mismos tres tamanos de entrada.

## 8. Referencias

- Cormen, T. H., Leiserson, C. E., Rivest, R. L. y Stein, C. *Introduction to Algorithms*. MIT Press.
- Documentacion de C++: `std::chrono`, `std::vector`, `std::sort` y `std::mt19937`.
