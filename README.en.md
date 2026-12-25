# vMAR.LSS

[Español](README.md) · [English](README.en.md)

## Purpose

Defines documents, identity and evidence.

## Flow

```mermaid
flowchart TD
  n0["Text"]
  n1["document"]
  n2["JSON"]
  n0 --> n1 --> n2
```

## Dependencies

No external vMAR dependencies.

Place LSS repositories in sibling directories with the names shown. Transitive dependencies are required. External revisions are pinned in the existing contracts and lock files. Record LSS commits after publication.

## Python

Requires Python 3.10+, CMake 3.21+ and a C23 compiler. The interface runs the C engine without additional Python packages. Run from the project root.

```bash
python3 python/vmar_lss_core.py build
python3 python/vmar_lss_core.py run -- 'es' 'Niño ve sol'
```

```python
from vmar_lss_core import analyze
result = analyze('es', 'Niño ve sol')
```

From the project root, run examples with PYTHONPATH=python to enable imports.

## Validation and publication

See RELEASE_ID.json for historical status and docs/VALIDACION_PUBLICACION.md for current checks. Preserve contracts and R references. Publish this directory as the repository root. The owner manages commits and publication.

H22 adds contextual contracts and pilot validation. See docs/VALIDACION_H22.md and docs/CONTRATO_H22.md.
