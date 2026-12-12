from pathlib import Path
from reportlab.lib import colors
from reportlab.lib.enums import TA_CENTER
from reportlab.lib.pagesizes import A4
from reportlab.lib.styles import ParagraphStyle, getSampleStyleSheet
from reportlab.lib.units import cm
from reportlab.platypus import (SimpleDocTemplate, Paragraph, Spacer, Table,
                                TableStyle, PageBreak)


BASE = Path(__file__).resolve().parent.parent
OUT = BASE / "output" / "pdf" / "Informe_Tecnico_PackOptima.pdf"
OUT.parent.mkdir(parents=True, exist_ok=True)

styles = getSampleStyleSheet()
styles.add(ParagraphStyle(name="TitleCenter", parent=styles["Title"], alignment=TA_CENTER,
                          textColor=colors.HexColor("#1F4E79"), spaceAfter=18))
styles.add(ParagraphStyle(name="H1Custom", parent=styles["Heading1"], textColor=colors.HexColor("#1F4E79"),
                          spaceBefore=10, spaceAfter=7))
styles.add(ParagraphStyle(name="BodyCustom", parent=styles["BodyText"], leading=15, spaceAfter=8))


def p(text, style="BodyCustom"):
    return Paragraph(text, styles[style])


def table(rows, widths=None):
    t = Table(rows, colWidths=widths, repeatRows=1, hAlign="LEFT")
    t.setStyle(TableStyle([
        ("BACKGROUND", (0, 0), (-1, 0), colors.HexColor("#1F4E79")),
        ("TEXTCOLOR", (0, 0), (-1, 0), colors.white),
        ("FONTNAME", (0, 0), (-1, 0), "Helvetica-Bold"),
        ("FONTSIZE", (0, 0), (-1, -1), 8.5),
        ("GRID", (0, 0), (-1, -1), 0.4, colors.HexColor("#808080")),
        ("VALIGN", (0, 0), (-1, -1), "MIDDLE"),
        ("BACKGROUND", (0, 1), (-1, -1), colors.HexColor("#F4F7FA")),
        ("LEFTPADDING", (0, 0), (-1, -1), 5),
        ("RIGHTPADDING", (0, 0), (-1, -1), 5),
        ("TOPPADDING", (0, 0), (-1, -1), 5),
        ("BOTTOMPADDING", (0, 0), (-1, -1), 5),
    ]))
    return t


story = [Spacer(1, 3 * cm), p("PACKOPTIMA", "TitleCenter"),
         p("Optimizacion de carga para reparto local", "TitleCenter"), Spacer(1, 1.2 * cm),
         p("Curso: Analisis y Diseno de Algoritmos"),
         p("Integrantes: [Nombre 1] - [Nombre 2] - [Nombre 3]"),
         p("Repositorio: https://github.com/AntMigu/PackOptima"),
         Spacer(1, 8 * cm), p("Informe tecnico - Examen Final 2026-2", "TitleCenter"), PageBreak()]

story += [p("1. Introduccion y planteamiento del problema", "H1Custom"),
          p("Una camioneta de reparto local tiene una capacidad limitada de peso y debe transportar paquetes con diferentes pesos y ganancias asociadas. El problema consiste en decidir que paquetes cargar para maximizar la ganancia total sin superar la capacidad disponible. Cada paquete puede cargarse una sola vez, por lo que se modela como una Mochila 0/1."),
          p("La entrada es una lista de paquetes, donde cada elemento tiene codigo, descripcion, peso entero en kilogramos y ganancia entera. Tambien se recibe la capacidad maxima. La salida muestra los paquetes elegidos, el peso ocupado y la ganancia obtenida por cada algoritmo."),
          p("El alcance es comparar una solucion exacta por Programacion Dinamica con una solucion heuristica por enfoque Voraz. No se consideran fracciones de paquetes, multiples camionetas, rutas ni costos de combustible."),
          p("2. Objetivos", "H1Custom"),
          p("Objetivo general: desarrollar y comparar algoritmos en C++ para optimizar la carga de una camioneta bajo una restriccion de capacidad."),
          p("Objetivos especificos: implementar Mochila 0/1 con Programacion Dinamica bottom-up; implementar un algoritmo Voraz por ganancia/peso; medir tiempos para instancias pequena, mediana y grande; y comparar calidad de solucion y complejidad teorica."),
          p("3. Diseno de algoritmos y estrategia", "H1Custom"),
          p("Programacion Dinamica: la funcion optimizarCargaDP usa una matriz dp. La celda dp[i][w] representa la mayor ganancia usando los primeros i paquetes y capacidad w. Para cada paquete compara no tomarlo con tomarlo si cabe. Al finalizar recorre la tabla hacia atras para reconstruir la solucion. Esta estrategia garantiza la solucion optima."),
          p("Algoritmo Voraz: la funcion optimizarCargaVoraz ordena los paquetes de mayor a menor por la relacion ganancia/peso y agrega cada uno si aun cabe. Es rapido, pero no garantiza optimalidad para Mochila 0/1, porque una decision local puede impedir una mejor combinacion global."),
          p("Se eligieron ambas estrategias para contrastar optimalidad frente a velocidad. DP es apropiado cuando se necesita la mayor ganancia; Voraz es util para una respuesta rapida."), PageBreak()]

story += [p("4. Estructuras de datos e implementacion", "H1Custom"),
          p("Paquete agrupa codigo, descripcion, peso y ganancia. vector&lt;Paquete&gt; almacena la entrada y las selecciones. ResultadoCarga contiene ganancia total, peso total y los paquetes elegidos. La tabla vector&lt;vector&lt;int&gt;&gt; dp almacena los subproblemas de DP. Voraz usa vector&lt;int&gt; indices para ordenar sin alterar la entrada original."),
          p("El menu permite ejecutar dos casos definidos, ingresar datos manualmente y lanzar experimentos. La opcion 4 crea instancias reproducibles con mt19937 y semillas fijas. Cada algoritmo se ejecuta diez veces y se informa su tiempo promedio en milisegundos mediante std::chrono::high_resolution_clock."),
          p("5. Pruebas y analisis experimental", "H1Custom"),
          p("Las pruebas automaticas comparan los algoritmos con los mismos conjuntos de datos. Se usan tres tamanos para observar el comportamiento conforme crece la entrada."),
          table([["Tamano", "Paquetes", "Capacidad", "Repeticiones"],
                 ["Pequeno", "30", "150 kg", "10"],
                 ["Mediano", "120", "600 kg", "10"],
                 ["Grande", "300", "1500 kg", "10"]], [4*cm, 3*cm, 4*cm, 4*cm]), Spacer(1, 10),
          p("Registro de resultados: ejecute la opcion 4 del programa compilado y copie los valores reales obtenidos en su equipo. Se evita inventar los tiempos porque dependen del procesador, compilador y carga del sistema."),
          table([["Tamano", "DP (ms)", "Voraz (ms)", "Ganancia DP", "Ganancia Voraz", "Diferencia"],
                 ["Pequeno", "____", "____", "____", "____", "____"],
                 ["Mediano", "____", "____", "____", "____", "____"],
                 ["Grande", "____", "____", "____", "____", "____"]], [2.6*cm]*6),
          Spacer(1, 10),
          p("El resultado esperado es que DP produzca una ganancia mayor o igual que Voraz. En el caso manual con capacidad 10, DP puede elegir E02 y E03 para obtener 280, mientras que Voraz toma E01 y E04 para obtener 250. Este caso demuestra que el criterio local no siempre alcanza el optimo."), PageBreak()]

story += [p("6. Analisis de complejidad", "H1Custom"),
          p("Para n paquetes y capacidad entera C, Programacion Dinamica tiene tiempo O(nC) y memoria O(nC), pues llena una tabla de (n + 1) x (C + 1). Su mejor y peor caso conservan el mismo orden porque recorre toda la tabla."),
          p("El algoritmo Voraz ordena n indices y luego recorre el vector: su tiempo es O(n log n) y su memoria adicional es O(n). El ordenamiento domina tanto en mejor como en peor caso."),
          p("La comparacion teorica coincide con la experimental esperada: DP crece mas al aumentar paquetes y capacidad, mientras que Voraz suele mantener tiempos mas bajos. Sin embargo, menor tiempo no implica mayor ganancia. DP se prefiere si se exige optimalidad y hay recursos suficientes; Voraz se prefiere si se requiere rapidez y se acepta una solucion aproximada."),
          p("7. Conclusiones", "H1Custom"),
          p("1. PackOptima resuelve un problema de seleccion de paquetes mediante dos estrategias estudiadas en el curso. 2. Programacion Dinamica entrega una solucion optima a cambio de mayor uso de tiempo y memoria. 3. Voraz es mas ligero y rapido, pero puede perder una combinacion global de mayor valor. 4. El modulo automatizado permite generar y comparar resultados reproducibles con tres tamanos de entrada."),
          p("8. Referencias", "H1Custom"),
          p("Cormen, T. H., Leiserson, C. E., Rivest, R. L. y Stein, C. Introduction to Algorithms. MIT Press."),
          p("Documentacion de C++: std::chrono, std::vector, std::sort y std::mt19937.")]


doc = SimpleDocTemplate(str(OUT), pagesize=A4, rightMargin=2*cm, leftMargin=2*cm,
                        topMargin=1.8*cm, bottomMargin=1.8*cm)
doc.build(story)
print(OUT)
