# Módulo 2: Geometrías CAD con Geant4 y GDML

## Propósito

Este módulo amplía el flujo de trabajo de Geant4 para incorporar geometrías CAD en formato STEP. Se estudia la metodología de GUIMesh, que usa FreeCAD para teselar sólidos y exportarlos como GDML, y se prepara un entorno reproducible para repetir sus pruebas.

## Objetivos

Al completar el módulo, se espera poder:

- Explicar el flujo STEP → teselado → GDML → Geant4.
- Relacionar la desviación máxima de malla (MMD) con precisión geométrica y coste computacional.
- Preparar un contenedor con FreeCAD y Geant4 habilitado para GDML.
- Validar geometrías importadas mediante inspección, pruebas de navegación, comparación de energía depositada y mediciones de rendimiento.

## Ruta del módulo

1. **Leer el paper:** conocer la motivación, el diseño de GUIMesh y los resultados publicados.
2. **Revisar la metodología:** identificar las geometrías, valores de MMD, fuentes y mediciones que se van a reproducir.
3. **Preparar el entorno:** construir un contenedor con FreeCAD, Geant4 y soporte GDML.
4. **Verificar el contenedor:** confirmar que FreeCAD puede leer STEP, producir GDML y que Geant4 carga esos archivos.
5. **Implementar el exportador STEP→GDML:** automatizar la conversión de volúmenes y materiales.
6. **Recrear las pruebas:** medir precisión, navegación, energía depositada, tiempo y memoria.

## Documentos

- [Resumen del paper y metodología](paper-guimesh.md): síntesis del artículo, pruebas de validación y conclusiones.
- [Guía del contenedor GUIMesh](guia-contenedor-guimesh.md): diseño del entorno, dependencias, pasos de construcción y criterios de aceptación.

## Próxima etapa

La siguiente etapa es escribir `Dockerfile` y `compose.yaml`, luego construir la imagen y verificar los criterios de aceptación antes de implementar el exportador STEP→GDML.

## Referencia

Pinto, M. y Gonçalves, P., *GUIMesh: a tool to import STEP geometries into Geant4 via GDML*, arXiv:1807.04319v1 (2018). [Paper en arXiv](https://arxiv.org/abs/1807.04319).
