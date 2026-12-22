# Escalabilidad R–C23 y coordinación vMAR

## Patrón observado

La documentación de vMAR.MLP describe un núcleo C23, el paquete R original y un consumidor Python separado. Su dependencia matemática de vMAR se reutiliza para integrar las ecuaciones de aprendizaje. La matriz pública distingue versiones del núcleo, R y Python. vMAR.ML separa observación y metacontrol, incorpora contrastes R–C23 y adaptadores a motores reales. La documentación consultada de ML describe consumo Python experimental y señala que no dispone de consumidor R .Call en esa distribución.

vMAR.NumAlg documenta fuentes R y validación independiente. vMAR.ADTR ofrece una arquitectura de productores, archivos de trayectoria y redes, junto con consumidores y referencias independientes. Estos patrones orientan H01.

## Aplicación a LSS

El núcleo C23 implementa los contratos lingüísticos. R aporta un consumidor y un oráculo independiente de intervalos. Las funciones históricas de Lexico, PLN, UDTMT, ADTRTextual y Expansion se contrastarán en sus hitos con casos congelados. El oráculo H01 es nuevo y no acredita paridad funcional con los paquetes originales.

La integración ADTR se realizará mediante adaptadores que preserven identidades, evidencia y versiones. Se revisarán las cabeceras de trajectory, relational_network y sus contratos antes de enlazar. El motor textual conservará las reglas de clasificación lingüística.

Prototypes y MLP podrán consumir características versionadas para clasificación y ML observará los estados reales de entrenamiento. H01 no enlaza estos motores. El diseño de experimentos se conserva desde el Plan Maestro. Cada integración fijará la revisión del repositorio oficial y comprobará las firmas disponibles.

## Política de fuentes

Los repositorios oficiales se obtendrán de https://github.com/RubenMoreValencia/ . Los ZIP de R constituyen la referencia histórica suministrada. Se registrarán URL, commit completo, versión nativa, ABI, opciones y resultados cuando se realice cada integración. No hay commits de dependencias fijados en H01.

## Referencias consultadas

- https://github.com/RubenMoreValencia/vMAR.MLP
- https://github.com/RubenMoreValencia/vMAR.MLP/blob/main/docs/PUBLIC_API_MATRIX.md
- https://github.com/RubenMoreValencia/vMAR.ML
- https://github.com/RubenMoreValencia/vMAR.NumAlg
- https://github.com/RubenMoreValencia/vMAR.ADTR/blob/main/docs/ARCHITECTURE.md

Las referencias describen el estado documentado al consultar la rama principal. La identidad del archivo consultado no sustituye al commit de una dependencia.
