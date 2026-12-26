# H26 · Evaluación ampliada R1
Corpus sintético de 20 documentos, 22 consultas en 11 pares ES/EN. Incluye afirmación, negación, modalidad, contradicción, ausencia de evidencia, intención desconocida, correferencia, ambigüedad, expansión, filtros y longitud. Las etiquetas son propuestas de referencia para revisión humana. No constituyen un corpus independiente validado.

## Terminal macOS
Extraer el ZIP fuera del proyecto. Desde la carpeta extraída, o mediante el bloque siguiente.

```bash
PUEBA=$(mktemp -d "$HOME/Downloads/LSS_H26_Corpus_XXXXXX")
unzip "$HOME/Downloads/LSS_H26_Corpus_R1.zip" -d "$PUEBA" && \
RAIZ="$HOME/Desktop/vMAR_LSS_Proyecto" && \
H26="$RAIZ/vMAR.LSS.ObservatorioSemantico/h26" && \
cmake -S "$PUEBA/corpus_H26" -B "$PUEBA/build" \
  -DLSS_ROOT="$RAIZ" -DH26_DIR="$H26" -DCMAKE_C_COMPILER=clang && \
cmake --build "$PUEBA/build" --target lss_h26_corpus --parallel && \
mkdir "$PUEBA/salida" && \
"$PUEBA/build/lss_h26_corpus" "$RAIZ/vMAR.LSS.ES/resources/es" \
  "$PUEBA/corpus_H26/data/documentos.tsv" "$PUEBA/corpus_H26/data/casos.tsv" \
  "$PUEBA/salida" > "$PUEBA/salida/indice.tsv" && \
Rscript "$PUEBA/corpus_H26/scripts/evaluar.R" "$PUEBA/corpus_H26/data" \
  "$PUEBA/salida" "$PUEBA/salida/indice.tsv" && \
python3 "$PUEBA/corpus_H26/scripts/verificar_exportaciones.py" \
  "$PUEBA/corpus_H26/data" "$PUEBA/salida" && \
printf '\nResultados en %s/salida\n' "$PUEBA"
```

## Lectura
resumen_casos.csv contiene estados, coincidencia con la etiqueta, CPU y métricas de recuperación de documentos. firmas.csv contiene métricas de firmas exactas en los casos anotados a ese nivel. indice.tsv conserva errores del motor. Cada consulta ejecutada exporta CSV, JSON y HTML. El verificador compara evidencias con los bytes del documento original.

Las métricas excluyen casos con ERROR y los contabilizan por separado en consola. La precisión o exhaustividad sin denominador se deja vacía. La etiqueta sustentada del caso de negación indica presencia de evidencia de una afirmación negativa, sin afirmar su opuesto. Las etiquetas de estado expresan el comportamiento deseado para el piloto. Las métricas de firmas solo cubren los casos marcados full. No miden exactitud general del lenguaje, correferencia ni traducción.

## Resultado de desarrollo
La compilación directa con C de la base disponible en este entorno ejecutó 21 de 22 consultas. El caso largo ES devolvió error del motor y el caso largo EN produjo evidencia. No se ejecutaron aquí CMake ni R. La revisión en el Mac del investigador permitirá contrastar estos resultados con su versión H26. El error requiere localizar la etapa responsable antes de corregirla.
