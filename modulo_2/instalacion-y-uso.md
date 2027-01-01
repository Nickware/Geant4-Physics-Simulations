# Instalación y uso del entorno GUIMesh

Esta guía explica cómo construir y ejecutar el contenedor de `modulo_2` desde cero. Está dirigida a cualquier usuario que quiera preparar el entorno para el flujo STEP → GDML → Geant4.

## 1. Requisitos

- Linux, macOS o Windows con Docker Engine/Desktop y Docker Compose v2.
- Git para clonar el repositorio.
- Conexión a Internet durante la construcción.
- Varios GB libres para descargas, compilación e imagen final. En la configuración comprobada, la imagen ocupó aproximadamente 2,7 GB.
- Memoria suficiente para compilar Geant4. El archivo `compose.yaml` usa ocho trabajos en paralelo; si la máquina tiene poca memoria, reducir `BUILD_JOBS` a `2` o `4`.

La imagen se basa en Debian 12, FreeCAD 0.20.2 y Geant4 11.3.2. Geant4 se compila desde código fuente con soporte GDML habilitado.

## 2. Obtener el repositorio

Clonar el repositorio y entrar al módulo:

```bash
git clone <URL_DEL_REPOSITORIO>
cd Geant4-Physics-Simulations/modulo_2
```

Si ya se tiene el repositorio, basta con cambiar al directorio `modulo_2/`.

## 3. Construir la imagen

```bash
docker compose build
```

La primera construcción descarga dependencias y compila Geant4, así que puede tardar varios minutos. Las construcciones posteriores reutilizan las capas guardadas por Docker.

## 4. Verificar la instalación

### Comprobar que FreeCAD se importa desde Python

```bash
docker compose run --rm guimesh /usr/bin/python3 -c 'import FreeCAD; print("FreeCAD", FreeCAD.Version())'
```

### Comprobar que GDML está habilitado y se puede cargar

```bash
docker compose run --rm guimesh /workspace/app/build/gdml-smoke /workspace/app/smoke.gdml
```

La salida debe incluir una línea que empieza por:

```text
GDML_OK world=
```

### Revisar la sintaxis del GDML de prueba

```bash
docker compose run --rm guimesh xmllint --noout /workspace/app/smoke.gdml
```

Una ejecución sin salida ni error indica que el XML está bien formado.

## 5. Usar el contenedor

Abrir una terminal interactiva dentro del entorno:

```bash
docker compose run --rm guimesh
```

Desde esa terminal se puede invocar Python/FreeCAD, Geant4 o las aplicaciones compiladas. Para salir:

```bash
exit
```

También se puede ejecutar un comando puntual sin abrir una terminal. Por ejemplo, mostrar la versión de Geant4:

```bash
docker compose run --rm guimesh geant4-config --version
```

## 6. Archivos de entrada y resultados

Compose monta dos carpetas del host dentro del contenedor:

| Carpeta local | Ruta en el contenedor | Uso |
| --- | --- | --- |
| `modulo_2/data/` | `/workspace/data/` | Archivos STEP de entrada y datos de trabajo |
| `modulo_2/results/` | `/workspace/results/` | GDML, logs y resultados de simulación |

Crear las carpetas si no existen:

```bash
mkdir -p data results
```

Los archivos guardados allí permanecen en el host al cerrar o eliminar un contenedor. Por ejemplo, copiar una geometría a `data/` la deja disponible como `/workspace/data/nombre.step`.

## 7. Reconstruir la imagen después de cambios

Si se modifica `Dockerfile`, `compose.yaml` o el código de `app/`, reconstruir y volver a verificar:

```bash
docker compose build --no-cache
docker compose run --rm guimesh /workspace/app/build/gdml-smoke /workspace/app/smoke.gdml
```

No hace falta reconstruir para cambiar archivos dentro de `data/` o `results/`.

## 8. Problemas comunes

- **`Cannot connect to the Docker daemon`:** iniciar Docker Engine/Desktop y confirmar que el usuario tenga permiso para usar Docker.
- **Falta de memoria durante la compilación:** bajar `BUILD_JOBS` en `compose.yaml` a `2` o `4` y repetir `docker compose build`.
- **Espacio insuficiente:** liberar espacio para la imagen, la caché de compilación y las carpetas de datos.
- **Cambios de sistema o dependencias:** la versión de Geant4 se fija en `compose.yaml`; FreeCAD proviene de los repositorios de Debian 12. Cambiar esas versiones puede cambiar resultados y requiere repetir las verificaciones.
- **La ruta STEP no aparece:** confirmar que el archivo esté en `modulo_2/data/`, porque esa carpeta se monta como `/workspace/data/`.

## 9. Alcance de la verificación

Las comprobaciones actuales confirman que FreeCAD/Python está disponible, que el XML de prueba es válido y que el parser GDML de Geant4 puede cargar un volumen mundo. También se probó manualmente exportar y volver a abrir un STEP desde FreeCAD.

Estas verificaciones no constituyen todavía la réplica experimental completa del paper. La siguiente etapa es implementar y probar el exportador STEP→GDML; después se añadirán las pruebas de geometría, navegación, energía depositada, tiempo y memoria.

## Documentos del módulo

- [README principal del módulo](README.md)
- [Resumen del paper y metodología](paper-guimesh.md)
- [Diseño técnico y verificaciones del contenedor](guia-contenedor-guimesh.md)
