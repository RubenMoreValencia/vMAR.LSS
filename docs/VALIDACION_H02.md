# Validación de la candidata H02

## Línea base

El investigador comunicó la compilación H01 con AppleClang 17 en macOS, CTest 1/1 y el oráculo R–C de 1477 intervalos aprobados. Esta candidata conserva los contratos H01 y añade la infraestructura H02.

## Ejecución en el entorno de preparación

GCC 14.2 con -std=c2x y advertencias estrictas. Las pruebas de contratos H01 e infraestructura H02 pasaron. La biblioteca compartida y un consumidor externo enlazado directamente funcionaron.

La prueba de intercambio pasó con el parser JSON de Python. Los esquemas document.v1 y profile.v1 se comprobaron con Draft 2020-12 y ejemplos válidos.

ASan y UBSan pasaron para las pruebas C H01 y H02 con detección de fugas desactivada por las restricciones del entorno. Las fugas quedan pendientes de comprobación.

## Pendiente en macOS

CMake, CTest y RStudio requieren validación local de H02. El entorno de preparación carecía de CMake y R. Ejecutar las instrucciones de README.md y conservar las salidas. La prueba R contrasta el oráculo histórico de intervalos y las etiquetas de idioma con un oráculo independiente.

La prueba de consumidor mediante instalación CMake y los sanitizadores locales permanecen pendientes de ejecución en macOS. La aceptación final del hito corresponde al investigador.
