# GUIMesh: resumen del paper y metodología

## Referencia

M. Pinto y P. Gonçalves, *GUIMesh: a tool to import STEP geometries into Geant4 via GDML*, arXiv:1807.04319v1 (2018). [Consultar el paper](https://arxiv.org/abs/1807.04319).

## Problema y objetivo

Geant4 no lee directamente archivos STEP, un formato de intercambio CAD común para geometrías de ingeniería. Convertir modelos complejos a mano puede llevar a pérdida de detalle y afectar los resultados de simulación. El trabajo presenta GUIMesh, una herramienta que emplea FreeCAD para importar STEP, teselar sus volúmenes y escribir GDML, formato que Geant4 puede cargar.

El objetivo del artículo es demostrar que ese flujo permite importar geometrías CAD y estudiar cómo la precisión de la teselación afecta la geometría resultante, la navegación de partículas, la energía depositada y el uso de recursos.

## Metodología de GUIMesh

GUIMesh se implementó en Python con una interfaz Tkinter y bibliotecas de FreeCAD. El flujo es:

1. Importar un archivo `.STEP` o `.STP` y obtener sus volúmenes mediante FreeCAD.
2. Teselar las superficies de cada volumen en triángulos. El parámetro principal es la **Maximum Mesh Deviation (MMD)**, que limita la desviación de la malla respecto de la superficie original.
3. Asignar materiales. El paper permite elegir materiales de la base NIST de Geant4 o definir mezclas; como STEP no contiene información de materiales, GUIMesh asigna silicio por defecto.
4. Escribir GDML: un archivo por volumen y un archivo “madre” que incluye el mundo y la jerarquía de volúmenes.
5. Cargar el archivo madre en Geant4 usando `G4GDMLParser`.

El paper indica que el programa original fue desarrollado con Python 2.7 y FreeCAD 0.15/0.16. El contenedor de este repositorio usa versiones posteriores; busca reproducir el procedimiento experimental, no reconstruir exactamente ese entorno histórico.

## Diseño de las pruebas

Los autores utilizaron cuatro casos geométricos: un cilindro de radio 5 mm y altura 10 mm, un toroide de radio exterior 10 mm y radio de sección 5 mm, una esfera de radio 5 mm y un sistema con una esfera interior de radio 2 mm encajada en una cavidad esférica dentro de una esfera exterior de radio 5 mm.

### Precisión geométrica

Se inspeccionaron visualmente los sólidos importados. Para el sistema de dos esferas se usaron MMD de 10, 1, 0.1, 0.01 y 0.001 mm. Se generaron 100 000 geantinos desde el centro y se registraron los cruces entre los volúmenes. A partir de esos puntos se calcularon radios medios y máximos para estimar la desviación de las superficies teseladas.

### Errores de navegación

Se generaron 100 000 geantinos desde una fuente esférica de radio 8 mm alrededor de cada geometría. Se contó la fracción de partículas que quedaron atascadas entre volúmenes y fueron abortadas por Geant4. El paper considera que el atasco ocurre cuando la posición de una partícula no cambia durante diez pasos consecutivos.

### Energía depositada

Se dispararon electrones de 100 keV a 500 MeV hacia esferas de silicio de radio 5 mm. Se compararon dos esferas teseladas, con MMD de 0.1 y 0.01 mm, frente a una esfera CSG construida con la clase nativa de Geant4. Se registró la energía depositada.

### Tiempo y memoria

Para el sistema de dos esferas se ejecutó una simulación de un millón de geantinos con cada MMD y con una geometría CSG de referencia. Se midieron tiempo de CPU y memoria máxima. El equipo informado fue un Intel Xeon E5540 a 2.53 GHz con 4 GB disponibles.

## Resultados principales

- Una MMD menor produjo una mejor aproximación de las superficies curvas. La desviación relativa fue mayor para la esfera interior pequeña que para la esfera exterior con el mismo MMD.
- Para las geometrías individuales con MMD de 0.1 mm, la fracción de eventos abortados fue inferior a 0.1 %; el toroide presentó más errores que el cilindro y la esfera.
- En el sistema de dos esferas, los eventos abortados disminuyeron al reducir la MMD: de 7.35 % con 10 mm a 0.000714 % con 0.001 mm.
- La esfera de MMD 0.01 mm dio una distribución de energía depositada muy similar a la esfera CSG. Con MMD 0.1 mm se observaron diferencias en la forma de la distribución, aunque la energía total difirió cerca de 1 %.
- La CSG fue más rápida que las geometrías teseladas. Al refinar la malla aumentaron el tiempo de cálculo y, en la configuración más precisa, el peso de la geometría en el uso de memoria.
- No se detectaron huecos ni solapamientos en los sólidos probados.

## Interpretación y límites

El resultado central es un compromiso: reducir MMD mejora la fidelidad y puede reducir errores de navegación, pero aumenta el coste de simulación y memoria. El valor adecuado depende del tamaño y la forma de cada volumen, así como de la precisión que requiera el estudio.

La validación cubre un conjunto acotado de geometrías y configuraciones. Por ello, los resultados muestran el funcionamiento del enfoque y la tendencia frente a MMD, pero no garantizan por sí solos la misma precisión para cualquier archivo STEP.

## Relación con este módulo

El repositorio ya contiene un contenedor con FreeCAD y Geant4 con GDML, además de una comprobación mínima que carga un GDML de prueba. La siguiente tarea es implementar el exportador STEP→GDML y luego reproducir gradualmente las pruebas del artículo. El protocolo para construir y ejecutar el entorno está en [Instalación y uso](instalacion-y-uso.md); los detalles técnicos del contenedor están en [Guía del contenedor](guia-contenedor-guimesh.md).
