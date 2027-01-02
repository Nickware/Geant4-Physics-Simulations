# Contenedor para replicar la metodología de GUIMesh

## Objetivo

Preparar un entorno Linux reproducible con las piezas necesarias para repetir el flujo del paper: importar STEP con FreeCAD, teselar la geometría, generar GDML y cargarlo en Geant4 para validar navegación, precisión, energía depositada y rendimiento.

## Qué propone el paper

El GUIMesh descrito en el artículo usa FreeCAD 0.15/0.16 y Python 2.7, y genera GDML a partir de los volúmenes STEP. Esas versiones son antiguas. Este contenedor busca reproducir **la metodología**, no congelar exactamente el entorno histórico: usará herramientas actuales y un exportador por lotes propio compatible con el FreeCAD empaquetado. Si se necesita reproducibilidad histórica, hará falta construir versiones antiguas aparte.

Geant4 debe compilarse con soporte GDML habilitado, que depende de Xerces-C++. El contenedor incluye utilidades de compilación, bibliotecas de FreeCAD, CMake, Xerces-C++, Python y herramientas de comprobación. Se recomienda trabajar por lotes dentro del contenedor; la GUI de FreeCAD del paper no es necesaria para los ensayos.

## Estructura prevista

```text
guimesh-repro/
├── Dockerfile
├── compose.yaml
├── .dockerignore
├── app/                 # scripts FreeCAD y aplicación Geant4
├── data/                # STEP de entrada y GDML generado
└── results/             # salidas de simulaciones y mediciones
```

Los directorios `data/` y `results/` se montarán desde el host para conservar los archivos fuera de la imagen.

## Herramientas del contenedor

- **FreeCAD y sus módulos Python** para leer archivos STEP y teselar sólidos.
- **Geant4** para importar GDML y ejecutar las pruebas de transporte.
- **GDML habilitado en Geant4**, mediante Xerces-C++.
- **CMake, compilador C++ y utilidades de construcción** para compilar Geant4 y la aplicación de prueba.
- **Python 3** para scripts de conversión y automatización.
- **Herramientas de inspección**: `xmllint` para revisar XML/GDML y utilidades básicas de shell.

## Decisión de instalación

Para evitar depender de que una distribución incluya un paquete Geant4 con la opción GDML activa, la imagen deberá compilar Geant4 desde el código fuente y habilitar `GEANT4_USE_GDML=ON`. La versión concreta se fijará mediante una etiqueta o checksum en el Dockerfile. Antes de fijarla, comprobar la compatibilidad del compilador y las dependencias de la versión elegida en la guía oficial de Geant4.

FreeCAD se instalará desde los paquetes de la distribución elegida. La imagen deberá comprobar que los módulos Python de FreeCAD son accesibles con el intérprete incluido; algunas distribuciones empaquetan FreeCAD para una versión específica de Python. Si no coinciden, se elegirá una base compatible o se usará el ejecutable de FreeCAD en modo consola para lanzar el script.

## Pasos de construcción y uso

1. Elegir una imagen base Linux con soporte vigente y fijar su versión, por ejemplo Ubuntu LTS.
2. Instalar FreeCAD, Python, CMake, compilador C++, Xerces-C++ y las dependencias listadas por la versión seleccionada de Geant4.
3. Descargar el código fuente de Geant4 desde CERN, fijando versión y checksum.
4. Configurar y compilar Geant4 con GDML habilitado; instalarlo en una ruta estable dentro de la imagen.
5. Compilar una aplicación mínima de Geant4 que use `G4GDMLParser` para cargar el archivo madre.
6. Añadir un script FreeCAD para abrir un STEP, recorrer sus sólidos, teselar con MMD configurable y escribir GDML que Geant4 pueda cargar.
7. Construir la imagen y verificar dentro del contenedor que FreeCAD puede importar STEP y que Geant4 puede analizar un GDML de prueba.
8. Montar `data/` y `results/` desde el host para ejecutar los ensayos sin reconstruir la imagen.

## Verificaciones de aceptación del contenedor

- FreeCAD abre un STEP de prueba y devuelve al menos un sólido.
- El exportador produce GDML bien formado, con materiales, sólidos y jerarquía de volúmenes.
- La aplicación Geant4 informa que GDML está habilitado y carga el GDML generado.
- Se puede ejecutar una macro de prueba con geantinos y registrar los eventos abortados.
- Las salidas sobreviven al detener y recrear el contenedor porque están en `results/` montado.

## Notas para la réplica experimental

- Registrar versiones exactas de la imagen base, FreeCAD, Geant4, compilador y Xerces-C++.
- Probar los MMD del paper: 10, 1, 0.1, 0.01 y 0.001 mm para el sistema de esferas; 0.1 mm para cilindro, toroide y esfera.
- Documentar unidades y transformaciones de cada volumen. No asumir que las coordenadas exportadas por FreeCAD ya están en el sistema esperado por GDML.
- Reproducir la comparación de energía con la misma configuración física, materiales, fuente, cortes y semillas aleatorias para CSG y malla.
- Separar pruebas de geometría, navegación, energía y benchmark; anotar las diferencias respecto al artículo, cuyo equipo era Xeon E5540 a 2.53 GHz con 4 GB disponibles.
- Los resultados dependen de la geometría y de la versión de Geant4; no usar las cifras publicadas como umbrales universales.

## Fuentes técnicas

- [Guía oficial de instalación de Geant4](https://geant4.web.cern.ch/documentation/dev/ig_html/InstallationGuide/index.html)
- [Prerrequisitos de Geant4](https://geant4.web.cern.ch/documentation/dev/ig_html/InstallationGuide/gettingstarted.html)
- [Documentación oficial de importación GDML](https://geant4.web.cern.ch/documentation/dev/bfad_html/ForApplicationDevelopers/Detector/Geometry/geomXML.html)
- [Documentación de FreeCAD sobre modo consola](https://github.com/FreeCAD/FreeCAD-documentation/blob/main/wiki/Start_up_and_Configuration.md)

## Contenedor implementado

La carpeta del módulo incluye ahora:

- `Dockerfile`: Debian 12, FreeCAD 0.20.2, Python 3, Xerces-C++ y Geant4 11.3.2 compilado con `GEANT4_USE_GDML=ON`.
- `compose.yaml`: servicio `guimesh`, con `data/` y `results/` montados para persistir los archivos de trabajo.
- `app/export_step_to_gdml.py`: conversor por lotes que importa STEP con FreeCAD, tesela los sólidos y escribe un GDML con material por defecto o asignaciones por etiqueta.
- `app/`: incluye también una aplicación C++ mínima y un GDML pequeño para comprobar la lectura con `G4GDMLParser`.

La compilación de Geant4 desde fuente puede tardar varios minutos en el primer build y consume varios GB. El número de trabajos puede ajustarse en `compose.yaml` según la memoria y los núcleos disponibles.

### Construcción y verificaciones realizadas

Desde `modulo_2/`:

```bash
docker compose build
docker compose run --rm guimesh /workspace/app/build/gdml-smoke /workspace/app/smoke.gdml
docker compose run --rm guimesh /usr/bin/python3 -c 'import FreeCAD; print(FreeCAD.Version())'
docker compose run --rm guimesh xmllint --noout /workspace/app/smoke.gdml
docker compose run --rm guimesh /usr/bin/python3 /workspace/app/export_step_to_gdml.py /workspace/data/modelo.step /workspace/results/modelo.gdml --mmd 0.1
docker compose run --rm guimesh /workspace/app/build/gdml-smoke /workspace/results/modelo.gdml
```

Se probó el exportador con un STEP generado desde FreeCAD que contenía una caja y un cilindro. El script detectó dos sólidos, generó GDML con MMD de 0.1 mm y Geant4 lo cargó con `GDML_OK world=world_PV`. Esta prueba verifica el flujo básico, pero aún falta ejecutar la batería experimental con las geometrías y materiales del paper.

## Siguiente etapa

El exportador STEP→GDML inicial ya está implementado. El siguiente paso es validar cilindro, toroide y esferas con varias MMD, y añadir pruebas de navegación, energía depositada y rendimiento.

La implementación actual genera un único GDML autocontenido. El artículo organiza la salida como archivos por volumen más un archivo madre; replicar ese diseño de archivos es una mejora pendiente si se requiere correspondencia de implementación además de reproducir la metodología.
