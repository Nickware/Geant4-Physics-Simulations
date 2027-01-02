# Módulo 2: Geometrías CAD con Geant4 y GDML

## Propósito

Este módulo explora cómo llevar geometrías mecánicas CAD en formato STEP a Geant4 mediante teselación y GDML. Parte del paper sobre GUIMesh y prepara un entorno reproducible con FreeCAD y Geant4 para desarrollar y evaluar ese flujo.

## Objetivos de aprendizaje

- Describir el proceso STEP → FreeCAD → malla triangular → GDML → Geant4.
- Comprender el efecto de la Maximum Mesh Deviation (MMD) sobre la precisión de la geometría y el coste computacional.
- Preparar y verificar el entorno FreeCAD/Geant4/GDML usando el contenedor del módulo.
- Implementar un exportador STEP→GDML y validarlo con las pruebas geométricas y de transporte presentadas en el paper.

## Recorrido

1. Leer el [resumen del paper y su metodología](paper-guimesh.md).
2. Construir y verificar el entorno siguiendo [Instalación y uso](instalacion-y-uso.md).
3. Consultar la [guía técnica del contenedor](guia-contenedor-guimesh.md) para conocer su diseño, dependencias y verificaciones.
4. Ejecutar el exportador STEP→GDML basado en FreeCAD.
5. Probar la geometría importada, la navegación, la energía depositada y el rendimiento frente a la referencia CSG.

## Estado actual

El contenedor está definido en `Dockerfile` y `compose.yaml`. Se construyó con Debian 12, FreeCAD 0.20.2 y Geant4 11.3.2 con soporte GDML. Se comprobó que FreeCAD/Python puede exportar y abrir STEP, y que Geant4 carga un GDML de prueba.

El exportador inicial ya está implementado y se probó con un STEP de dos sólidos. Geant4 cargó el GDML generado. La réplica científica aún no está completa: falta ampliar la validación a las geometrías y mediciones del paper.

## Archivos del módulo

- [Instalación y uso del entorno](instalacion-y-uso.md): instrucciones reproducibles para usuarios, desde la construcción hasta las verificaciones.
- [Resumen del paper y metodología](paper-guimesh.md): motivación, procedimiento experimental, resultados y límites del artículo.
- [Guía técnica del contenedor](guia-contenedor-guimesh.md): decisiones de diseño, criterios de aceptación y comandos de comprobación.

## Referencia

Pinto, M. y Gonçalves, P., *GUIMesh: a tool to import STEP geometries into Geant4 via GDML*, arXiv:1807.04319v1 (2018). [Paper en arXiv](https://arxiv.org/abs/1807.04319).
