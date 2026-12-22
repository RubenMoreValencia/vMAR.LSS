# Validación de la candidata H01

## Ejecutado en el entorno de preparación

GCC 14.2, compilación C2x con -Wall -Wextra -Wpedantic -Werror. El ejecutable de contratos pasó. make check compiló y ejecutó las pruebas y el ejemplo.

Se ejecutó un binario con AddressSanitizer y UndefinedBehaviorSanitizer con la detección de fugas desactivada debido a las restricciones del entorno. Pasó la prueba de contratos. La comprobación de fugas permanece pendiente.

Los casos incluyen UTF-8 válido e inválido, límites de bytes, texto español e inglés, duplicados, referencias ausentes y conteos de anotaciones.

## Pendiente de aceptación local

Ejecutar CMake y CTest en macOS, validar instalación, ejecutar los sanitizadores disponibles y correr scripts/validar_H01.R desde RStudio. CMake y R no estuvieron disponibles en el entorno de preparación. El puente R y su oráculo requieren esa comprobación. Conservar las salidas de consola junto con la versión de compilador y R.

La prueba del puente examina todos los intervalos de un pequeño banco de textos, incluidos límites fuera de rango. Su aceptación verifica la estructura de offsets, no la interpretación semántica.

## Cierre

Registrar los resultados reales y las diferencias observadas. Una vez revisados, el investigador podrá aceptar H01 e iniciar H02 según el Plan Maestro.
