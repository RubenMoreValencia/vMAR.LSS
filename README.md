# vMAR.LSS

[Español](README.md) · [English](README.en.md)

## Función

Define documentos, identidad y evidencia.

## Flujo

```mermaid
flowchart TD
  n0["Texto"]
  n1["documento"]
  n2["JSON"]
  n0 --> n1 --> n2
```

## Dependencias

Sin dependencias externas vMAR.

Ubica los repositorios LSS como carpetas hermanas con los nombres indicados. Se requieren las dependencias transitivas. Las revisiones externas se fijan en los contratos y archivos lock existentes. Registra los commits LSS después de publicar.

## Python

Requiere Python 3.10+, CMake 3.21+ y un compilador C23. La interfaz ejecuta el motor C sin paquetes Python adicionales. Ejecuta desde la raíz del proyecto.

```bash
python3 python/vmar_lss_core.py build
python3 python/vmar_lss_core.py run -- 'es' 'Niño ve sol'
```

```python
from vmar_lss_core import analyze
result = analyze('es', 'Niño ve sol')
```

Desde la raíz, ejecuta los ejemplos con PYTHONPATH=python para habilitar las importaciones.

## Validación y publicación

Consulta RELEASE_ID.json para el estado histórico y docs/VALIDACION_PUBLICACION.md para las comprobaciones actuales. Conserva los contratos y referencias R. Publica el contenido de esta carpeta como raíz del repositorio. Los commits y la publicación corresponden al propietario.

## LSS-H22 · Candidato de validación

La revisión H22 añade contratos contextuales compatibles con las interfaces existentes. Consulte [la validación](docs/VALIDACION_H22.md) para el alcance y las limitaciones.
