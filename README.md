# Simulación Computacional en Física

Este repositorio alberga el material del curso Simulación Computacional en Física enmarcado en Electromagnetismo, Física Moderna y Nuclear con Métodos Monte Carlo.

---

## Descripción General del Curso

El curso brinda una inmersión profunda y práctica en la simulación de la interacción de partículas con la materia. Combinando una sólida base teórica con habilidades computacionales avanzadas, se centra en la aplicación de métodos Monte Carlo utilizando el potente toolkit **Geant4** y la suite de análisis de datos **ROOT**, programando en **C++**.

Los estudiantes explorarán los principios fundamentales del electromagnetismo, la física moderna y la física nuclear desde una perspectiva computacional. Aprenderán a diseñar, implementar y analizar simulaciones complejas, cruciales en:

- Física de altas energías
- Física médica
- Ciencia espacial
- Protección radiológica
- Física nuclear aplicada

---

## Objetivos de Aprendizaje Clave

Al finalizar el curso, los participantes serán capaces de:

- Comprender y aplicar los principios físicos que rigen la interacción de partículas con materiales diversos.
- Dominar los fundamentos y la aplicación práctica de los métodos **Monte Carlo** para resolver problemas estocásticos en física.
- Desarrollar y optimizar aplicaciones de simulación en **C++**, empleando Programación Orientada a Objetos.
- Construir y configurar geometrías de detectores y entornos experimentales complejos usando **Geant4**.
- Ejecutar simulaciones de transporte de partículas en **Geant4**, seleccionando y personalizando modelos físicos (electromagnéticos y hadrónicos).
- Analizar y visualizar datos generados por las simulaciones mediante el framework **ROOT**.
- Interpretar los resultados de las simulaciones, relacionándolos con la teoría física y evaluando incertidumbres y limitaciones.

---

## Temas Principales Cubiertos

El programa está estructurado en los siguientes módulos:

- **Fundamentos de C++:**  
  Repaso y profundización en POO, gestión de memoria y uso de librerías estándar.
- **Métodos Monte Carlo:**  
  Generación de números aleatorios, muestreo de distribuciones, integración Monte Carlo y técnicas de reducción de varianza.
- **Electromagnetismo en Geant4:**  
  Procesos EM clave (ionización, bremsstrahlung, Compton, fotoeléctrico, etc.) y su configuración en Geant4.
- **Física Moderna y Relativista:**  
  Cinemática de partículas y fenómenos como la radiación Cherenkov.
- **Física Nuclear y Hadrónica en Geant4:**  
  Decaimientos radiactivos (G4RadioactiveDecay), interacción de neutrones y modelos hadrónicos.
- **Análisis de Datos con ROOT:**  
  Herramientas para lectura, procesamiento, visualización y ajuste de datos provenientes de simulaciones.

---

## Organización del Repositorio

El material se divide entre unidades de aprendizaje y recursos transversales:

- **[installation/](installation/):** instalación general de Geant4, ROOT y dependencias. Es un prerrequisito compartido.
- **[modulo_1/](modulo_1/README.md):** fundamentos de simulación con Geant4 mediante B1, B4 y `rdecay01`, con guías de análisis ROOT.
- **[modulo_2/](modulo_2/README.md):** importación de geometrías CAD STEP mediante FreeCAD y GDML, basada en el paper GUIMesh.
- **[referencias/](referencias/README.md):** catálogo transversal de ejemplos Geant4, ecosistema, integración Geant4/ROOT y PyROOT.

## Ruta de Aprendizaje y Flujo de Trabajo

Se recomienda avanzar por el repositorio en este orden:

1. Preparar las dependencias con **`installation/`**.
2. Seguir la secuencia práctica de **[Módulo 1](modulo_1/README.md)**: B1, B4, `rdecay01` y su análisis con ROOT.
3. Avanzar a **[Módulo 2](modulo_2/README.md)** para geometrías CAD, teselado y GDML.
4. Consultar los recursos de **[referencias](referencias/README.md)** cuando se necesiten otros ejemplos o herramientas.

Este recorrido conecta los objetivos teóricos del curso con un ciclo reproducible de trabajo:

```text
Instalación -> fundamentos Geant4 -> geometrías CAD/GDML -> análisis y referencias
```

---

## Audiencia

Este curso está dirigido a estudiantes de posgrado o de último año de grado en:

- Física
- Ingeniería nuclear
- Ingeniería biomédica
- Ciencia de materiales
- Áreas afines

Requisito: Tener conocimientos previos de física general y programación básica en C++.
