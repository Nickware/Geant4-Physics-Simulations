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

## 4. Verificar las herramientas instaladas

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

## 5. Crear una geometría STEP de prueba

Si todavía no se tiene un modelo CAD propio, FreeCAD puede crear una caja y un cilindro, exportarlos a STEP y guardar la prueba en `data/`:

```bash
docker compose run --rm guimesh /usr/bin/python3 -c 'import FreeCAD as App, Part; doc=App.newDocument("step_test"); box=doc.addObject("Part::Box", "Box"); box.Length=10; box.Width=12; box.Height=14; cyl=doc.addObject("Part::Cylinder", "Cylinder"); cyl.Radius=3; cyl.Height=20; cyl.Placement.Base=App.Vector(20,0,0); doc.recompute(); Part.export([box,cyl], "/workspace/data/prueba.step"); print("STEP creado en /workspace/data/prueba.step")'
```

Para usar un STEP real, copiarlo a `data/` en el host y sustituir `prueba.step` por su nombre en los pasos siguientes.

## 6. Convertir STEP a GDML

Ejecutar el conversor con la MMD de 0.1 mm y material de silicio:

```bash
docker compose run --rm guimesh \
  /usr/bin/python3 /workspace/app/export_step_to_gdml.py \
  /workspace/data/prueba.step /workspace/results/prueba.gdml \
  --mmd 0.1 --material G4_Si
```

La salida debe reportar `STEP_GDML_OK` y el número de sólidos exportados. El parámetro `--mmd` está en milímetros y su valor predeterminado es `0.1`.

## 7. Validar el GDML con XML y Geant4

Primero comprobar que el XML está bien formado y después pedirle al parser de Geant4 que lea la geometría:

```bash
docker compose run --rm guimesh xmllint --noout /workspace/results/prueba.gdml
docker compose run --rm guimesh \
  /workspace/app/build/gdml-smoke /workspace/results/prueba.gdml
```

La primera orden termina sin mensajes si el XML es válido. La segunda debe imprimir una línea `GDML_OK world=...`.

## 8. Asignar materiales por sólido (opcional)

El material predeterminado es `G4_Si`. Para asignar otros materiales, crear `data/materiales.json` con etiquetas de sólido que FreeCAD muestra al importar el STEP:

```json
{
  "Solid": "G4_Al",
  "Solid001": "G4_Cu"
}
```

Ejecutar de nuevo el exportador indicando el archivo:

```bash
docker compose run --rm guimesh \
  /usr/bin/python3 /workspace/app/export_step_to_gdml.py \
  /workspace/data/prueba.step /workspace/results/prueba-materiales.gdml \
  --mmd 0.1 --materials-json /workspace/data/materiales.json
```

Validar `prueba-materiales.gdml` con los comandos del paso 7. Los nombres de materiales deben existir en Geant4.

## 9. Repetir con distintas MMD

Para comenzar el barrido descrito en el paper, repetir los pasos 6 y 7 para cada valor:

```bash
for mmd in 10 1 0.1 0.01 0.001; do
  docker compose run --rm guimesh \
    /usr/bin/python3 /workspace/app/export_step_to_gdml.py \
    /workspace/data/prueba.step "/workspace/results/prueba-mmd-${mmd}.gdml" \
    --mmd "$mmd"
  docker compose run --rm guimesh xmllint --noout \
    "/workspace/results/prueba-mmd-${mmd}.gdml"
  docker compose run --rm guimesh \
    /workspace/app/build/gdml-smoke "/workspace/results/prueba-mmd-${mmd}.gdml"
done
```

Este bucle comprueba conversión y lectura, pero todavía no reproduce las mediciones de precisión, navegación, energía, tiempo o memoria. Esas pruebas son la etapa experimental siguiente.

## 10. Usar una terminal interactiva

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

## 11. Archivos de entrada y resultados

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

## 12. Reconstruir la imagen después de cambios

Si se modifica `Dockerfile`, `compose.yaml` o el código de `app/`, reconstruir y volver a verificar:

```bash
docker compose build --no-cache
docker compose run --rm guimesh /workspace/app/build/gdml-smoke /workspace/app/smoke.gdml
```

No hace falta reconstruir para cambiar archivos dentro de `data/` o `results/`.

## 13. Problemas comunes

- **`Cannot connect to the Docker daemon`:** iniciar Docker Engine/Desktop y confirmar que el usuario tenga permiso para usar Docker.
- **Falta de memoria durante la compilación:** bajar `BUILD_JOBS` en `compose.yaml` a `2` o `4` y repetir `docker compose build`.
- **Espacio insuficiente:** liberar espacio para la imagen, la caché de compilación y las carpetas de datos.
- **Cambios de sistema o dependencias:** la versión de Geant4 se fija en `compose.yaml`; FreeCAD proviene de los repositorios de Debian 12. Cambiar esas versiones puede cambiar resultados y requiere repetir las verificaciones.
- **La ruta STEP no aparece:** confirmar que el archivo esté en `modulo_2/data/`, porque esa carpeta se monta como `/workspace/data/`.
- **Material no reconocido al cargar GDML:** usar nombres de material disponibles en Geant4 (por ejemplo, `G4_Si`, `G4_Al`, `G4_Cu`) y revisar que cada entrada JSON corresponda a la etiqueta del sólido importado.

## 14. Alcance de la verificación

Las comprobaciones actuales confirman que FreeCAD/Python está disponible, que el exportador convierte un STEP de prueba de dos sólidos, que el XML es válido y que el parser GDML de Geant4 carga el resultado. Esto valida el flujo básico, pero no certifica todavía geometrías CAD arbitrarias ni reemplaza las pruebas de precisión, navegación y energía del paper.

Estas verificaciones confirman el flujo básico, pero no constituyen todavía la réplica experimental completa del paper. El exportador actual escribe un único GDML autocontenido; después se ampliará la validación a las geometrías, navegación, energía depositada, tiempo y memoria del estudio.

## 15. Documentos del módulo

- [README principal del módulo](README.md)
- [Resumen del paper y metodología](paper-guimesh.md)
- [Diseño técnico y verificaciones del contenedor](guia-contenedor-guimesh.md)
