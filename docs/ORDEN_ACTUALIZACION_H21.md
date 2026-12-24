# LSS-H21 · Orden de actualización de repositorios

H13–H20 aprobados por el investigador. H21 se entrega como candidato de cierre
con verificación local reproducible. La aceptación formal y publicación quedan
a cargo del investigador.

## Carpetas de entrega

| Orden | Repositorio | Contenido acumulado |
|---:|---|---|
| 01 | vMAR.LSS.PLN | H13 sintaxis, H14 correferencia, H15 alcance |
| 02 | vMAR.LSS.UDTMT | H16 memoria entre documentos y revisiones |
| 03 | vMAR.LSS.ADTR.Textual | H15 coordinación textual, modalidad y evidencia |
| 04 | vMAR.LSS.Expansion | H17 pertinencia y H18 curación |
| 05 | vMAR.LSS.Multilingue | H19 coordinación lingüística y motor ES |
| 06 | vMAR.LSS.EN | H19 perfil inglés y contraste |
| 07 | vMAR.LSS.ObservatorioSemantico | H20 análisis integrado y exportación |
| 08 | vMAR.LSS.Validacion | H18 curación, H20 evaluación y expediente |
| 09 | vMAR.LSS.Distribucion | H21 SDK, consumidores y cierre |

## Dependencias que se conservan

vMAR.LSS, vMAR.LSS.ES y vMAR.LSS.Lexico son bases requeridas que no cambian
en esta entrega. vMAR.ADTR, vMAR, vMAR.Prototypes y vMAR.MLP son proveedores
externos fijados en validation/h20/docs/proveedores.lock de Distribucion.
No se deben reemplazar con estas carpetas.

## Cómo incorporar

1. Descomprimir la entrega fuera de los repositorios.
2. En cada repositorio local correspondiente, copiar el contenido de su carpeta
   de entrega a la raíz del repositorio, incluidos los archivos ocultos.
   Conservar su carpeta .git y su historial. Revisar los cambios en GitHub Desktop.
3. Mantener los nueve repositorios y las tres bases como hermanos en
   /Users/rubenmorevalencia/Desktop/vMAR_LSS_Proyecto.
4. Una vez incorporadas las nueve carpetas, ejecutar desde Distribucion
   `bash scripts/validar_c_h21.sh` y continuar en RStudio.
5. Revisar H21_EXPEDIENTE.json y las evidencias del directorio de ejecución.
   Realizar los commits y la publicación desde GitHub Desktop en el orden 01–09.

La entrega contiene árboles completos de fuentes. No incluye .git ni productos
de compilación. Antes de publicar, comprobar que no se eliminó ningún archivo
local propio del repositorio. El orden reduce referencias a versiones antiguas.
