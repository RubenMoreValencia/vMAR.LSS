# Contrato contextual LSS v1

Cada candidato contiene identidad, lema, método, evidencia, prioridad y rasgos. Los valores ausentes son NULL o cadena vacía. Los rasgos disponibles son categoría, género, número, persona, tiempo y modo. Los nombres de valores deben pertenecer al mismo vocabulario del productor y del contexto.

Para un candidato i, el número de coincidencias m_i cuenta los rasgos solicitados que están presentes y coinciden. Una discrepancia conocida descarta el candidato. Entre los restantes se minimiza la prioridad p_i y, en caso de igualdad, se maximiza m_i. Un empate conserva la ambigüedad. Un candidato único con rasgos solicitados ausentes produce evidencia insuficiente. Sin contexto se admite una coincidencia única de máxima prioridad. No se estima una probabilidad.

lss_ctx_resolve recibe arreglos propiedad del consumidor. No conserva punteros. El resultado selected es un índice desde cero o SIZE_MAX. Las decisiones conservan el primer rasgo conflictivo. Una entrada inválida devuelve 1. La función no debe utilizarse después de un error.

lss_ctx_key compone las secuencias españolas de vocal con acento agudo, u con diéresis y n con tilde. Convierte a minúsculas ASCII y Latin-1, y unifica la comilla curva derecha. El resultado se libera con vmar_lss_string_free. No implementa normalización Unicode general. Las posiciones se calculan sobre los bytes del documento original.

lss_ctx_expand consulta una tabla piloto ES/EN. Las partes son vistas estáticas y comparten el intervalo del token original. El llamador conserva ese intervalo y la regla aplicada. No se generaliza la segmentación de clíticos.

La API histórica permanece disponible. Las claves contextuales preservan ñ y acentos. El perfil histórico puede plegarlos para la comparación R. El resultado puede diferir deliberadamente en esas entradas.
