# vMAR.LSS.Distribucion

Distribución H21 de vMAR.LSS bajo la filosofía DSNeuralRNAS.
Integra el SDK C23, las verificaciones de interoperabilidad y el expediente local.

## Requisitos

macOS con Clang C23, CMake 3.21+, Git, Python 3 y R/RStudio.
Los repositorios LSS deben estar como carpetas hermanas. Se requieren también
vMAR.LSS, vMAR.LSS.ES y vMAR.LSS.Lexico. Los proveedores vMAR, Prototypes,
MLP y ADTR se recuperan por revisión fijada cuando están disponibles localmente
o desde GitHub si hace falta conexión. Las revisiones están en
`validation/h20/docs/proveedores.lock`.

## Lion C

Desde la carpeta del repositorio:

```bash
bash scripts/validar_c_h21.sh
```

El script ejecuta H20 en una zona aislada, instala el SDK y prueba el consumidor
externo C y el puente Python. El resultado final esperado es
`H21 C/SDK PASS. Siguiente paso R.`.

## RStudio

```r
base <- "/Users/rubenmorevalencia/Desktop/vMAR_LSS_Proyecto"
run <- readLines(file.path(base, ".h21-validation", "latest.txt"), warn=FALSE)[1]
source(file.path(run, "validar_H21_completo.R"), encoding="UTF-8")
```

Para otra raíz, definir `LSS_ROOT` tanto en la terminal como en R. El script R
repite las regresiones H20, comprueba el SDK instalado y sella el expediente.
El resultado esperado es `H21 C + SDK + Python + R + regresiones H20 PASS`.

## Evidencias y límites

En el directorio `run` se guardan H21_C_PASS.txt, H21_PYTHON_PASS.txt,
H21_R_PASS.txt, H21_EXPEDIENTE.json y las evidencias H20.
El expediente verifica las huellas de las fuentes de los nueve repositorios.
El corpus H20 incluido es sintético. La generalización externa queda pendiente.
La aceptación formal H21 corresponde al investigador.

## SDK

`find_package(vMAR_LSS CONFIG REQUIRED)` proporciona los objetivos
`vMAR_LSS::validacion`, `vMAR_LSS::integrado`, `vMAR_LSS::native_es` y los
objetivos de cada biblioteca. El prefijo se entrega al consumidor mediante
CMAKE_PREFIX_PATH. Las bibliotecas compartidas y los recursos se instalan juntos.

## Publicación

Conservar el historial de cada repositorio. Copiar el contenido de cada carpeta
de entrega a la raíz de su repositorio local. Revisar cambios y publicar en el
orden indicado en el expediente de entrega H21. Los commits y la publicación
se realizan desde la aplicación del propietario.
