# Contratos generales H02

## Catálogo de perfiles

Un perfil contiene id, language, revision, normalization, tokenization, morphology, syntax, semantics y resource_id. Son cadenas UTF-8 no vacías. Los campos de proceso identifican configuraciones externas versionables. El catálogo copia los campos al agregarlos.

Los identificadores son únicos. La pareja idioma y revisión también es única dentro del catálogo. La comparación del idioma ignora mayúsculas ASCII. La revisión se compara literalmente. La búsqueda exige coincidencia completa y no aplica fallback entre idiomas.

La validación admite 2 a 8 letras ASCII seguidas opcionalmente por subtags alfanuméricos de 1 a 8 caracteres separados por guiones. Esta gramática es un subconjunto operativo, no una validación completa de BCP 47. El contrato histórico de documento H01 conserva su etiqueta como cadena opaca.

## Rasgos

Un conjunto de rasgos almacena pares clave y valor UTF-8 no vacíos. Las claves son sensibles a mayúsculas y únicas. Una segunda inserción de la misma clave devuelve duplicado. El conjunto es independiente de la cadena features de los tokens H01. Su integración estructurada con tokens se definirá en el hito léxico.

## Intercambio

vmar_lss_document_json produce un documento JSON UTF-8 con schema_version lss.document.v1. El orden de los arrays sigue el orden de inserción. Las cadenas se escapan según JSON. El llamador libera el resultado con vmar_lss_string_free.

El esquema document.v1 verifica la forma de los campos. La validez de intervalos respecto de bytes UTF-8, la unicidad de identificadores y las referencias cruzadas requieren las comprobaciones del núcleo. El exportador no implementa importación JSON.

profile.v1 describe la representación documental de perfiles. H02 proporciona el catálogo C y el esquema. La lectura y escritura de manifiestos de perfil en disco quedan para H03.

## Propiedad y compatibilidad

Los objetos opacos se liberan con sus funciones free. Las vistas del catálogo y de rasgos son prestadas. Descartarlas tras una inserción exitosa o la liberación del propietario. El catálogo y el conjunto no ofrecen sincronización interna.

Los símbolos H01 permanecen disponibles y sus estructuras no cambian. Las API H02 se encuentran en infra.h. Los cambios de disposición de estructuras públicas requerirán una revisión ABI.
