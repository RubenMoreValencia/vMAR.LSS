# vMAR.LSS

Infraestructura científica común para la familia Léxico Sintáctico Semántico de vMAR. Filosofía DSNeuralRNAS.

## Estado

**LSS-H02 — candidata local 0.2.0-h02**. Conserva la API H01 y añade catálogo de perfiles de idioma, conjuntos de rasgos, exportación JSON y esquemas de intercambio. La ABI declarada permanece en 1. La aceptación en macOS y RStudio de esta candidata está pendiente.

La implementación define y valida representaciones suministradas por productores. La tokenización automática, los diccionarios españoles y el aprendizaje se incorporarán en sus hitos. H03 se dedica a recursos españoles y manifiestos.

## Directorio previsto

`/Users/rubenmorevalencia/Desktop/vMAR_LSS_Proyecto/vMAR.LSS`

El ZIP contiene el proyecto completo. Extraer primero en una carpeta de revisión y comparar con el directorio existente. Conservar cualquier historial .git y cambios locales. Los commits y la publicación corresponden al investigador.

## CLion y terminal

Requiere CMake 3.21 o posterior y un compilador compatible con C23. Python 3 habilita la prueba adicional de intercambio JSON.

```sh
cmake -S . -B build-h02 -DCMAKE_BUILD_TYPE=Debug
cmake --build build-h02 --parallel
ctest --test-dir build-h02 --output-on-failure
./build-h02/lss_example
./build-h02/lss_exchange
```

Se espera que CTest ejecute contracts, infrastructure y json_exchange cuando Python esté disponible.

Alternativa básica con GCC o Clang y Python 3

```sh
make check
```

## RStudio

Desde la raíz del proyecto

```r
source("scripts/validar_H02.R", encoding = "UTF-8")
```

El script compila un puente temporal con R CMD SHLIB. Contrasta el oráculo H01 de intervalos UTF-8 y el oráculo H02 de etiquetas de idioma. Requiere las herramientas de compilación de R.

## Instalación y consumidor externo

```sh
cmake --install build-h02 --prefix "$HOME/.local/vmar-lss-h02"
cmake -S examples/consumer -B build-consumer -DCMAKE_PREFIX_PATH="$HOME/.local/vmar-lss-h02"
cmake --build build-consumer
./build-consumer/consumer
```

El consumidor usa find_package(vmar_lss 0.2 CONFIG REQUIRED) y el target vmar_lss::vmar_lss.

## Documentación

- docs/CONTRATOS_H01.md conserva las reglas originales de documentos y anotaciones.
- docs/CONTRATOS_H02.md define perfiles, rasgos e intercambio.
- docs/ESCALABILIDAD.md describe la coordinación con vMAR.
- docs/VALIDACION_H02.md identifica resultados y verificaciones pendientes.
- schemas/ contiene los esquemas JSON de documento y perfil.

Los motores vMAR externos permanecen fuera del núcleo H02. Su integración se realizará mediante revisiones verificadas de los repositorios oficiales.
