# Contratos científicos H01

## Representación

Un documento D contiene identidad, etiqueta de idioma y texto original UTF-8. Sus anotaciones comprenden tokens T, dependencias sintácticas S y relaciones semánticas R. Las anotaciones se suministran desde un productor externo en esta versión.

D = (id, idioma, texto, T, S, R).

Un token conserva identificador, lema, categoría, rasgos, método y productor. Su intervalo [inicio, fin) se expresa en bytes UTF-8 sobre el texto original, desde cero. Los extremos deben coincidir con límites de escalares Unicode. Un token requiere intervalo no vacío. Los rasgos se conservan como cadena opaca en H01 y su esquema estructurado se definirá antes de la integración léxica.

Una dependencia contiene identificador, núcleo, dependiente, tipo, productor e intervalo de evidencia. Ambos extremos deben referirse a tokens existentes y diferentes. H01 no impone árbol único, ausencia de ciclos o una taxonomía sintáctica cerrada.

Una relación contiene identificador, origen, operador, destino, tipo, polaridad, modalidad, productor y evidencia. Los tres extremos deben existir como tokens. La API admite operadores y etiquetas suministrados por el productor. Las relaciones implícitas o multipalabra requieren una ampliación del contrato de referencias.

## Idioma

La etiqueta de idioma se conserva como cadena UTF-8 no vacía. Se admiten etiquetas como es y en. La validación completa de BCP 47, las variantes regionales y los perfiles lingüísticos quedan para la extensión de recursos. El núcleo no traduce, normaliza ni identifica automáticamente el idioma.

## Evidencia

Los intervalos se validan estructuralmente. Una relación o dependencia exige evidencia no vacía. La validación de límites no demuestra que el fragmento sostenga la interpretación. El productor debe registrar polaridad y modalidad adecuadas.

## Memoria y errores

El documento copia las cadenas recibidas al crear o agregar objetos. El llamador libera el documento mediante vmar_lss_document_free. Las vistas devueltas son prestadas. Se deben descartar tras una adición exitosa o la liberación del documento. Las operaciones que fallan no agregan anotaciones.

Se rechazan identificadores duplicados dentro de cada colección. Los estados incluyen argumento inválido, UTF-8 inválido, intervalo inválido, falta de memoria, duplicado y referencia ausente. Las funciones de entrada basadas en cadenas C requieren terminación NUL y no admiten NUL internos como parte del texto.

## Alcance

La ABI declarada es 1 para esta candidata. Su estabilidad pública queda sujeta a la aceptación y a la política de versiones. Los tipos de documento son opacos. Las estructuras públicas de anotación forman parte de la ABI y cualquier cambio de disposición exigirá revisión de compatibilidad.

Las extensiones de memoria textual, transformación y modelos se especificarán en sus hitos. Se conservarán revisiones y procedencia cuando se incorporen.
