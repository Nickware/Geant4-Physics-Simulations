# Módulo 1: Fundamentos de simulación con Geant4

Este módulo introduce el flujo básico de trabajo en Geant4 mediante ejemplos prácticos: construir y ejecutar una aplicación, observar el transporte en campos y estudiar una aplicación de decaimiento radiactivo. Las guías de ROOT acompañan la inspección de resultados.

## Recorrido sugerido

1. [B1: simulación básica de detector](basico/B1/README.md)
2. [B4: transporte en campo magnético](basico/B4/README.md)
3. [rdecay01: decaimiento radiactivo](aplicaciones/radioactivatedecay/rdecay01/README.md)
4. [Análisis de resultados de rdecay01 con ROOT](analisis/ROOT/rdecay01.md)

## Referencias y herramientas complementarias

- [Guía general de análisis con ROOT](analisis/ROOT/README.md)
- [Ejemplos de Geant4](../referencias/geant4-examples-guide/Readme.md)
- [Instalación del entorno](../installation/README.md)

## Relación con C++

Las aplicaciones y ejemplos de Geant4 se programan principalmente en C++, así que este módulo practica C++ aplicado a simulación: clases, compilación con CMake, geometría, materiales, transporte y acciones de usuario. No sustituye un módulo de fundamentos del lenguaje; se asume programación básica en C++ como requisito previo y se profundiza en ella dentro de problemas de física.
